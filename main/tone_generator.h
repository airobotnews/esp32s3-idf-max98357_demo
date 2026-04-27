#ifndef TONE_GENERATOR_H
#define TONE_GENERATOR_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Sine wave lookup table size (power of 2 for efficient indexing)
#define TONE_GEN_TABLE_SIZE 1024

/**
 * @brief Initialize tone generator with pre-calculated sine table
 *
 * @param sample_rate Audio sample rate in Hz
 * @param frequency Initial tone frequency in Hz
 * @return true on success, false on failure
 */
bool tone_generator_init(uint32_t sample_rate, float frequency);

/**
 * @brief Fill buffer with stereo sine wave samples
 *
 * @param buffer Pointer to int16_t buffer (stereo interleaved: LRLRLR...)
 * @param num_samples Number of stereo sample pairs to generate
 * @param amplitude Amplitude scaling factor (0.0 to 1.0)
 */
void tone_generator_fill_buffer(int16_t *buffer, size_t num_samples, float amplitude);

/**
 * @brief Change the output frequency
 *
 * @param frequency New frequency in Hz
 */
void tone_generator_set_frequency(float frequency);

/**
 * @brief Set the amplitude/volume
 *
 * @param amplitude Amplitude value (0.0 = silence, 1.0 = maximum)
 */
void tone_generator_set_amplitude(float amplitude);

/**
 * @brief Get current frequency
 *
 * @return float Current frequency in Hz
 */
float tone_generator_get_frequency(void);

/**
 * @brief Get current amplitude
 *
 * @return float Current amplitude (0.0 to 1.0)
 */
float tone_generator_get_amplitude(void);

#ifdef __cplusplus
}
#endif

#endif // TONE_GENERATOR_H
