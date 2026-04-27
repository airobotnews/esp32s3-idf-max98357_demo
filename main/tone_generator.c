#include "tone_generator.h"
#include <math.h>
#include <string.h>

// Sine wave lookup table (pre-calculated)
static float sine_table[TONE_GEN_TABLE_SIZE];

// Tone generator state
static uint32_t sample_rate = 44100;
static float frequency = 440.0f;
static float amplitude = 0.5f;
static double phase = 0.0;
static double phase_increment = 0.0;

/**
 * @brief Pre-calculate sine wave lookup table
 */
static void calculate_sine_table(void)
{
    for (int i = 0; i < TONE_GEN_TABLE_SIZE; i++) {
        sine_table[i] = sinf(2.0f * M_PI * (float)i / (float)TONE_GEN_TABLE_SIZE);
    }
}

/**
 * @brief Update phase increment based on current frequency and sample rate
 */
static void update_phase_increment(void)
{
    phase_increment = (double)frequency / (double)sample_rate * (double)TONE_GEN_TABLE_SIZE;
}

bool tone_generator_init(uint32_t init_sample_rate, float frequency)
{
    // Calculate sine lookup table
    calculate_sine_table();

    // Set sample rate
    sample_rate = init_sample_rate;

    // Set initial parameters
    tone_generator_set_frequency(frequency);
    tone_generator_set_amplitude(0.5f); // Default to 50% amplitude

    // Reset phase
    phase = 0.0;

    return true;
}

void tone_generator_fill_buffer(int16_t *buffer, size_t num_samples, float amplitude)
{
    if (buffer == NULL || num_samples == 0) {
        return;
    }

    // Clamp amplitude to valid range
    if (amplitude < 0.0f) amplitude = 0.0f;
    if (amplitude > 1.0f) amplitude = 1.0f;

    const float max_value = 32767.0f * amplitude;

    for (size_t i = 0; i < num_samples; i++) {
        // Get index into lookup table
        int index = (int)phase % TONE_GEN_TABLE_SIZE;
        if (index < 0) index += TONE_GEN_TABLE_SIZE;

        // Get sample value from lookup table and apply amplitude
        float sample = sine_table[index] * max_value;

        // Convert to int16_t
        int16_t sample_int = (int16_t)sample;

        // Stereo output: duplicate to both channels (LRLRLR...)
        buffer[i * 2] = sample_int;     // Left channel
        buffer[i * 2 + 1] = sample_int; // Right channel

        // Update phase
        phase += phase_increment;
        
        // Wrap phase to prevent overflow
        if (phase >= (double)TONE_GEN_TABLE_SIZE) {
            phase -= (double)TONE_GEN_TABLE_SIZE;
        }
    }
}

void tone_generator_set_frequency(float freq)
{
    if (freq < 0.0f) freq = 0.0f;
    
    frequency = freq;
    update_phase_increment();
}

void tone_generator_set_amplitude(float amp)
{
    if (amp < 0.0f) amp = 0.0f;
    if (amp > 1.0f) amp = 1.0f;
    
    amplitude = amp;
}

float tone_generator_get_frequency(void)
{
    return frequency;
}

float tone_generator_get_amplitude(void)
{
    return amplitude;
}
