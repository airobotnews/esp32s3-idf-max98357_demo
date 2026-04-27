#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_err.h"
#include "audio_driver.h"
#include "tone_generator.h"

// Include Kconfig generated header
#include "sdkconfig.h"

static const char *TAG = "MAIN";

// Audio buffer configuration
#define AUDIO_BUFFER_SAMPLES 256  // Number of stereo sample pairs
#define AUDIO_BUFFER_SIZE (AUDIO_BUFFER_SAMPLES * 4)  // 2 channels * 2 bytes per sample

// Task configuration
#define AUDIO_TASK_STACK_SIZE 4096
#define AUDIO_TASK_PRIORITY 5

/**
 * @brief Main audio playback task
 * Continuously generates and plays test tone
 */
static void audio_playback_task(void *pvParameters)
{
    ESP_LOGI(TAG, "Audio playback task started");

    // Allocate audio buffer (DMA-capable memory)
    int16_t *audio_buffer = (int16_t *)malloc(AUDIO_BUFFER_SIZE);
    if (audio_buffer == NULL) {
        ESP_LOGE(TAG, "Failed to allocate audio buffer");
        vTaskDelete(NULL);
        return;
    }

    ESP_LOGI(TAG, "Audio buffer allocated: %d bytes", AUDIO_BUFFER_SIZE);
    ESP_LOGI(TAG, "Generating %.1f Hz test tone...", tone_generator_get_frequency());
    ESP_LOGI(TAG, "Amplitude: %.0f%%", tone_generator_get_amplitude() * 100.0f);

    int loop_count = 0;
    // Main playback loop
    while (1) {
        // Fill buffer with sine wave samples
        tone_generator_fill_buffer(audio_buffer, AUDIO_BUFFER_SAMPLES, 
                                   tone_generator_get_amplitude());

        // Write to I2S
        size_t bytes_written = audio_driver_write(audio_buffer, AUDIO_BUFFER_SIZE, 
                                                   portMAX_DELAY);

        if (bytes_written != AUDIO_BUFFER_SIZE) {
            ESP_LOGW(TAG, "I2S write incomplete: expected %d, got %d bytes", 
                     AUDIO_BUFFER_SIZE, bytes_written);
        }

        // Print status every 100 loops
        loop_count++;
        if (loop_count % 100 == 0) {
            ESP_LOGI(TAG, "Audio streaming... (loop %d, last write: %d bytes)", 
                     loop_count, bytes_written);
        }

        // Feed watchdog (optional, for long-running tasks)
        vTaskDelay(pdMS_TO_TICKS(1));
    }

    // Cleanup (unreachable in normal operation)
    free(audio_buffer);
    vTaskDelete(NULL);
}

void app_main(void)
{
    ESP_LOGI(TAG, "=======================================");
    ESP_LOGI(TAG, "ESP32-S3 MAX98357A Audio Driver Demo");
    ESP_LOGI(TAG, "=======================================");

    esp_err_t ret;

    // Step 1: Initialize I2S driver
    ESP_LOGI(TAG, "Initializing I2S driver...");
    ret = audio_driver_init(AUDIO_DEFAULT_SAMPLE_RATE, AUDIO_DEFAULT_BITS_PER_SAMPLE);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize audio driver: %s", esp_err_to_name(ret));
        ESP_LOGE(TAG, "System halted!");
        while (1) {
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }

    // Step 2: Initialize tone generator
    ESP_LOGI(TAG, "Initializing tone generator...");
    
    // Get configuration from Kconfig
    uint32_t sample_rate = CONFIG_AUDIO_SAMPLE_RATE;
    float frequency = (float)CONFIG_AUDIO_TEST_FREQUENCY;
    float amplitude = (float)CONFIG_AUDIO_AMPLITUDE_PERCENT / 100.0f;
    
    ESP_LOGI(TAG, "Sample rate: %lu Hz", sample_rate);
    ESP_LOGI(TAG, "Frequency: %.1f Hz", frequency);
    ESP_LOGI(TAG, "Amplitude: %.0f%%", amplitude * 100.0f);
    
    tone_generator_init(sample_rate, frequency);

    // Step 3: Create audio playback task
    ESP_LOGI(TAG, "Creating audio playback task...");
    xTaskCreate(audio_playback_task, 
                "audio_playback",
                AUDIO_TASK_STACK_SIZE,
                NULL,
                AUDIO_TASK_PRIORITY,
                NULL);

    ESP_LOGI(TAG, "System running - listening for 440Hz tone");
    ESP_LOGI(TAG, "Connect speaker to MAX98357A output");
}
