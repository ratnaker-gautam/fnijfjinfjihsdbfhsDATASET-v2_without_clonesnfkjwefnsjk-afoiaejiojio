//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

#define SAMPLE_RATE 44100 // Sample rate in Hz
#define FREQUENCY 440.0    // Frequency of the sine wave (A4 note)
#define DURATION 5          // Duration in seconds
#define BUFFER_SIZE (SAMPLE_RATE * DURATION)

void generate_sine_wave(float *buffer, int size, float frequency, int sample_rate) {
    for (int i = 0; i < size; i++) {
        buffer[i] = 0.5f * sinf((2.0f * M_PI * frequency * i) / sample_rate);
    }
}

void apply_hamming_window(float *buffer, int size) {
    for (int i = 0; i < size; i++) {
        buffer[i] *= 0.54 - 0.46 * cosf((2 * M_PI * i) / (size - 1));
    }
}

void write_wav_file(const char *filename, float *buffer, int size, int sample_rate) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Could not open file for writing: %s\n", filename);
        return;
    }

    // Write WAV header
    fwrite("RIFF", 1, 4, file);
    uint32_t chunk_size = 36 + size * sizeof(int16_t);
    fwrite(&chunk_size, sizeof(uint32_t), 1, file);
    fwrite("WAVE", 1, 4, file);
    fwrite("fmt ", 1, 4, file);
    uint32_t subchunk1_size = 16;
    fwrite(&subchunk1_size, sizeof(uint32_t), 1, file);
    uint16_t audio_format = 1;
    fwrite(&audio_format, sizeof(uint16_t), 1, file);
    uint16_t num_channels = 1;
    fwrite(&num_channels, sizeof(uint16_t), 1, file);
    fwrite(&sample_rate, sizeof(uint32_t), 1, file);
    uint32_t byte_rate = sample_rate * num_channels * sizeof(int16_t);
    fwrite(&byte_rate, sizeof(uint32_t), 1, file);
    uint16_t block_align = num_channels * sizeof(int16_t);
    fwrite(&block_align, sizeof(uint16_t), 1, file);
    uint16_t bits_per_sample = 16;
    fwrite(&bits_per_sample, sizeof(uint16_t), 1, file);
    fwrite("data", 1, 4, file);
    uint32_t subchunk2_size = size * sizeof(int16_t);
    fwrite(&subchunk2_size, sizeof(uint32_t), 1, file);

    // Write samples
    for (int i = 0; i < size; i++) {
        int16_t sample = (int16_t)(buffer[i] * INT16_MAX);
        fwrite(&sample, sizeof(int16_t), 1, file);
    }

    fclose(file);
}

int main() {
    printf("Brace yourself! The sound wave generation program is about to unfold...\n");

    float *buffer = (float *)malloc(BUFFER_SIZE * sizeof(float));
    if (!buffer) {
        printf("Memory allocation failed!\n");
        return -1;
    }

    printf("Generating a beautiful sine wave at %f Hz...\n", FREQUENCY);
    generate_sine_wave(buffer, BUFFER_SIZE, FREQUENCY, SAMPLE_RATE);
    
    printf("Applying Hamming window to soften the edges...\n");
    apply_hamming_window(buffer, BUFFER_SIZE);

    printf("Writing to a WAV file...\n");
    write_wav_file("sine_wave.wav", buffer, BUFFER_SIZE, SAMPLE_RATE);

    printf("The WAV file has been written successfully! Check sine_wave.wav!\n");

    free(buffer);
    printf("Memory cleanup done. Program finished!\n");

    return 0;
}