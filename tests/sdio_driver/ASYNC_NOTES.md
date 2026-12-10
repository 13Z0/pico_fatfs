# Async write API of the SDIO driver (sdio-async branch only)

This branch keeps the asynchronous write API of the SDIO driver public. The main branch keeps the
same code as static functions inside `sdio/sdio_card.c` and offers only blocking writes, because the
async API was not worth its complexity in the trial below.

The integrated form of this API (this branch) has not been tested on hardware. It was tested before
the integration, in the SDIO proof of concept inside the pico_spdif_recorder repository.

## API

Declared in `sdio/sdio_card.h`:

```c
int sdio_write_blocks_start(const void* buf, uint32_t lba, uint32_t count);
int sdio_write_blocks_poll(void);
```

- `sdio_write_blocks_start()` calculates the CRC of the blocks, sends CMD24 (1 block) or CMD25
  (multiple blocks) and starts the DMA transfer, then returns
  - `count` is 1 to `SDIO_MAX_BLOCKS` (64), `buf` must be aligned to 4 bytes and kept unchanged until
    the write has finished
- `sdio_write_blocks_poll()` returns `SDIO_BUSY` while the write is in progress, then its result
  (`SDIO_OK` or an error). For multiple blocks, CMD12 is sent from poll and the busy after it is
  also waited for in poll
- No other driver call (read, write, status) is allowed while a write is in progress
  (`SDIO_ERR_STATE`)
- `sdio_write_blocks()` (blocking) is these two functions with a polling loop
- FatFs (`disk_write()`) does not use the async API: it expects the write to have finished when it
  returns

## Benchmark in the test firmware

`w` in `tests/sdio_driver` writes `m` MB (16 / 64 / 256 / 1024) to the middle of the card in chunks
of `k` blocks (1 / 8 / 16 / 32 / 64) by the async API with two buffers: the next chunk is filled
while the current one is written. It shows the throughput, the CPU time blocked in
`sdio_write_blocks_start()`, the latency per chunk with a histogram, and verifies the data by
reading it back.

WARNING: `w` destroys data in the written area of the card.

## What async writing gives

- Only CPU time: the CPU is free during the DMA transfer and while the card is busy
- No bandwidth: the write speed is limited by the busy time inside the card and by the CMD25
  boundary of 64 blocks. The CRC is calculated by the CPU before sending, so that time does not go
  away either
- It helps only when all of these apply: sectors are written directly without FatFs, the writing
  core has other work at the same time (which cannot be moved to the other core), and preparing
  the data needs CPU time. A FatFs user rarely meets all of them

## Trial in the S/PDIF recorder

pico_spdif_recorder (branch `try-sdio-poc-async` of that repository) tried the async API by
splitting its WAV buffer into two halves and writing 20 buffers at a time.

- 24 bit / 192 KHz recording with forced file split at 4 GB ran without errors with blocking
  writes already
- Card wait about 20 ms, margin of the sample queue about 79 ms (blocking writes)
- The async writes added only about 20 ms of margin, which did not justify the complexity, so the
  recorder stayed with blocking writes
