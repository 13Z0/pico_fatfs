#include "../common/benchmark.h"

int main()
{
    // default for a board wired for both SPI and SDIO:
    //   SDIO: CLK GP2, CMD GP3, DAT0 - DAT3 GP4 - GP7 (pio0)
    //   SPI:  SCK GP2, MOSI GP3, MISO GP4, CS GP7 (spi0)
    pico_fatfs_load_auto_default();
    pico_fatfs_spi_config_t spi_config;
    pico_fatfs_get_spi_config(&spi_config);
    pico_fatfs_sdio_config_t sdio_config;
    pico_fatfs_get_sdio_config(&sdio_config);

    // modify below if customized configuration is needed
    //spi_config.pin_cs = 5;
    //sdio_config.pin_dat0 = 8;
    //sdio_config.pio = pio1;
    //sdio_config.high_speed = false;
    const pico_fatfs_if_t mode = PICO_FATFS_IF_AUTO;  // selected by '*' at the prompt

    while (true) {
        benchmark(spi_config, sdio_config, mode);
    }

    return 0;
}
