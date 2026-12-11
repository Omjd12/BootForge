idf_component_register(
    SRCS "host_bootloader2.c"
    INCLUDE_DIRS "."
    EMBED_FILES "target_firmware/hello_world.bin"
    REQUIRES
        esp-serial-flasher
        esp_driver_uart
        esp_driver_gpio
)