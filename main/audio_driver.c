#include "audio_driver.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "driver/i2s_std.h"
#include <string.h>

static const char *TAG = "AUDIO_DRV";

static i2s_chan_handle_t tx_handle = NULL;

esp_err_t audio_driver_init(uint32_t sample_rate, i2s_data_bit_width_t bits_per_sample)
{
    esp_err_t ret;

    // Configure SD_MODE GPIO pin for MAX98357A
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << I2S_SD_MODE_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ret = gpio_config(&io_conf);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to configure SD_MODE GPIO: %s", esp_err_to_name(ret));
        return ret;
    }

    // Initialize I2S channel configuration
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO, I2S_ROLE_MASTER);
    chan_cfg.auto_clear = true; // Auto clear TX buffer on underflow

    ret = i2s_new_channel(&chan_cfg, &tx_handle, NULL);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to create I2S channel: %s", esp_err_to_name(ret));
        return ret;
    }

    // Configure I2S standard mode
    i2s_std_config_t std_cfg = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(sample_rate),
        .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(bits_per_sample, I2S_SLOT_MODE_STEREO),
        .gpio_cfg = {
            .mclk = I2S_GPIO_UNUSED,
            .bclk = I2S_BCLK_GPIO,
            .ws = I2S_LRCLK_GPIO,
            .dout = I2S_DOUT_GPIO,
            .din = I2S_GPIO_UNUSED,
            .invert_flags = {
                .mclk_inv = false,
                .bclk_inv = false,
                .ws_inv = false,
            },
        },
    };

    ret = i2s_channel_init_std_mode(tx_handle, &std_cfg);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize I2S channel: %s", esp_err_to_name(ret));
        i2s_del_channel(tx_handle);
        tx_handle = NULL;
        return ret;
    }

    // Enable I2S channel to start clock generation
    ret = i2s_channel_enable(tx_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to enable I2S channel: %s", esp_err_to_name(ret));
        i2s_del_channel(tx_handle);
        tx_handle = NULL;
        return ret;
    }

    ESP_LOGI(TAG, "I2S channel enabled - clocks should be running");

    // Enable the amplifier
    audio_driver_enable_amp();

    ESP_LOGI(TAG, "I2S driver initialized successfully");
    ESP_LOGI(TAG, "  Sample Rate: %lu Hz", sample_rate);
    ESP_LOGI(TAG, "  Bit Depth: %d bits", bits_per_sample == I2S_DATA_BIT_WIDTH_16BIT ? 16 : 32);
    ESP_LOGI(TAG, "  BCLK: GPIO%d, LRCLK: GPIO%d, DIN: GPIO%d", 
             I2S_BCLK_GPIO, I2S_LRCLK_GPIO, I2S_DOUT_GPIO);
    ESP_LOGI(TAG, "  SD_MODE: GPIO%d (Amplifier enabled)", I2S_SD_MODE_GPIO);

    return ESP_OK;
}

size_t audio_driver_write(const void *src, size_t size, TickType_t timeout)
{
    if (tx_handle == NULL) {
        ESP_LOGE(TAG, "I2S channel not initialized");
        return 0;
    }

    size_t bytes_written = 0;
    esp_err_t ret = i2s_channel_write(tx_handle, src, size, &bytes_written, timeout);

    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "I2S write error: %s", esp_err_to_name(ret));
        return 0;
    }

    return bytes_written;
}

esp_err_t audio_driver_stop(void)
{
    if (tx_handle == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    esp_err_t ret = i2s_channel_disable(tx_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to stop I2S channel: %s", esp_err_to_name(ret));
        return ret;
    }

    ESP_LOGI(TAG, "I2S transmission stopped");
    return ESP_OK;
}

esp_err_t audio_driver_deinit(void)
{
    if (tx_handle == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    // Disable amplifier
    audio_driver_disable_amp();

    esp_err_t ret = i2s_del_channel(tx_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to delete I2S channel: %s", esp_err_to_name(ret));
        return ret;
    }

    tx_handle = NULL;
    ESP_LOGI(TAG, "I2S driver deinitialized");
    return ESP_OK;
}

void audio_driver_enable_amp(void)
{
    gpio_set_level(I2S_SD_MODE_GPIO, 1);
    ESP_LOGD(TAG, "MAX98357A amplifier enabled");
}

void audio_driver_disable_amp(void)
{
    gpio_set_level(I2S_SD_MODE_GPIO, 0);
    ESP_LOGD(TAG, "MAX98357A amplifier disabled");
}
