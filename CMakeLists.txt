if (NOT TARGET pico_fatfs_diskio)

    add_subdirectory(pio/spi pio_spi)

    # FatFs disk I/O (disk_*()) by SPI, without FatFs itself
    # for applications that provide their own FatFs (ff.h, diskio.h, ffconf.h on the include path)
    add_library(pico_fatfs_diskio INTERFACE)

    target_sources(pico_fatfs_diskio INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/tf_card.c
        ${CMAKE_CURRENT_LIST_DIR}/diskio_dispatch.c
    )

    target_include_directories(pico_fatfs_diskio INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}
    )

    target_link_libraries(pico_fatfs_diskio INTERFACE
        pico_stdlib
        hardware_clocks
        hardware_pio
        hardware_spi
        pio_spi
    )

    # FatFs R0.15 with disk I/O by SPI
    add_library(pico_fatfs INTERFACE)

    target_sources(pico_fatfs INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/fatfs/ff.c
        ${CMAKE_CURRENT_LIST_DIR}/fatfs/ffsystem.c
        ${CMAKE_CURRENT_LIST_DIR}/fatfs/ffunicode.c
    )

    target_include_directories(pico_fatfs INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/fatfs
        ${CMAKE_CURRENT_LIST_DIR}/fatfs/conf
    )

    target_link_libraries(pico_fatfs INTERFACE
        pico_fatfs_diskio
    )

    # SDIO (4-bit SD bus by PIO + DMA), linked in addition to pico_fatfs or pico_fatfs_diskio
    add_library(pico_fatfs_sdio INTERFACE)

    pico_generate_pio_header(pico_fatfs_sdio ${CMAKE_CURRENT_LIST_DIR}/sdio/sdio.pio)

    target_sources(pico_fatfs_sdio INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/sdio/sdio_card.c
        ${CMAKE_CURRENT_LIST_DIR}/sdio/sdio_diskio.c
    )

    target_include_directories(pico_fatfs_sdio INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/sdio
    )

    target_compile_definitions(pico_fatfs_sdio INTERFACE
        PICO_FATFS_SDIO=1
    )

    target_link_libraries(pico_fatfs_sdio INTERFACE
        pico_fatfs_diskio
        pico_stdlib
        hardware_clocks
        hardware_dma
        hardware_pio
    )
endif()
