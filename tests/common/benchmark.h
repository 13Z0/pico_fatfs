#pragma once

#include "tf_card.h"

int benchmark(pico_fatfs_spi_config_t config);

#if PICO_FATFS_SDIO
// mode: interface mode selected by '*' at the prompt (PICO_FATFS_IF_SPI / SDIO / AUTO)
int benchmark(pico_fatfs_spi_config_t spi_config, pico_fatfs_sdio_config_t sdio_config, pico_fatfs_if_t mode);
#endif
