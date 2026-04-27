#ifndef AUDIO_DRIVER_H
#define AUDIO_DRIVER_H

#include <stdint.h>
#include <stddef.h>
#include "esp_err.h"
#include "driver/i2s_std.h"
#include "freertos/FreeRTOS.h"
#include "sdkconfig.h"

#ifdef __cplusplus
extern "C" {
#endif

// I2S GPIO pins for ESP32-S3 (from Kconfig)
#define I2S_BCLK_GPIO   CONFIG_I2S_BCLK_GPIO    // Bit Clock
#define I2S_LRCLK_GPIO  CONFIG_I2S_LRCLK_GPIO   // Left/Right Clock (Word Select)
#define I2S_DOUT_GPIO   CONFIG_I2S_DOUT_GPIO    // Data Out to MAX98357A DIN
#define I2S_SD_MODE_GPIO CONFIG_I2S_SD_MODE_GPIO // Shutdown mode control

// Default audio configuration
#define AUDIO_DEFAULT_SAMPLE_RATE   44100
#define AUDIO_DEFAULT_BITS_PER_SAMPLE I2S_DATA_BIT_WIDTH_16BIT
#define AUDIO_DEFAULT_DMA_BUF_COUNT 6
#define AUDIO_DEFAULT_DMA_FRAME_NUM 256

/**
 * @brief Initialize I2S driver for MAX98357A
 *
 * @param sample_rate Audio sample rate in Hz (e.g., 44100)
 * @param bits_per_sample Bits per sample (e.g., I2S_DATA_BIT_WIDTH_16BIT)
 * @return esp_err_t ESP_OK on success, error code otherwise
 */
esp_err_t audio_driver_init(uint32_t sample_rate, i2s_data_bit_width_t bits_per_sample);

/**
 * @brief Write audio data to I2S
 *
 * @param src Pointer to audio data buffer
 * @param size Size of data in bytes
 * @param timeout Timeout in ticks (use portMAX_DELAY for blocking)
 * @return size_t Number of bytes written, or 0 on error
 */
size_t audio_driver_write(const void *src, size_t size, TickType_t timeout);

/**
 * @brief Stop I2S transmission
 *
 * @return esp_err_t ESP_OK on success
 */
esp_err_t audio_driver_stop(void);

/**
 * @brief Deinitialize I2S driver and free resources
 *
 * @return esp_err_t ESP_OK on success
 */
esp_err_t audio_driver_deinit(void);

/**
 * @brief Enable MAX98357A amplifier (set SD_MODE high)
 */
void audio_driver_enable_amp(void);

/**
 * @brief Disable MAX98357A amplifier (set SD_MODE low)
 */
void audio_driver_disable_amp(void);

#ifdef __cplusplus
}
#endif

#endif // AUDIO_DRIVER_H
