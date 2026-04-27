idf_component_register(SRCS "main.c" "audio_driver.c" "tone_generator.c"
                    INCLUDE_DIRS "."
                    REQUIRES esp_driver_i2s freertos esp_driver_gpio)
