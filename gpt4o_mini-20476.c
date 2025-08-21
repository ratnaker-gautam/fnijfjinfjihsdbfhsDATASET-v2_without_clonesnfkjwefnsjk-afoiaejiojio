//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define SAMPLE_RATE 44100
#define DURATION 5
#define FREQUENCY 440.0 // Frequency of the tone in Hz
#define AMPLITUDE 0.5   // Amplitude of the tone
#define BUFFER_SIZE (SAMPLE_RATE * DURATION)

void generate_sine_wave(double *buffer, int size, double frequency, double amplitude) {
    double time_increment = 1.0 / SAMPLE_RATE;
    for (int i = 0; i < size; i++) {
        double time = i * time_increment;
        buffer[i] = amplitude * sin(2 * M_PI * frequency * time);
    }
}

void save_wav_file(const char *filename, double *buffer, int size) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    // Write WAV file header
    fwrite("RIFF", 1, 4, file);
    int chunk_size = 36 + size * sizeof(double);
    fwrite(&chunk_size, sizeof(int), 1, file);
    fwrite("WAVE", 1, 4, file);
    fwrite("fmt ", 1, 4, file);
    int subchunk1_size = 16;
    fwrite(&subchunk1_size, sizeof(int), 1, file);
    short audio_format = 3; // 24-bit float
    fwrite(&audio_format, sizeof(short), 1, file);
    short num_channels = 1;  // Mono
    fwrite(&num_channels, sizeof(short), 1, file);
    int sample_rate = SAMPLE_RATE;
    fwrite(&sample_rate, sizeof(int), 1, file);
    int byte_rate = SAMPLE_RATE * num_channels * (sizeof(double));
    fwrite(&byte_rate, sizeof(int), 1, file);
    short block_align = num_channels * (sizeof(double));
    fwrite(&block_align, sizeof(short), 1, file);
    short bits_per_sample = 24; // Bits per sample
    fwrite(&bits_per_sample, sizeof(short), 1, file);
    fwrite("data", 1, 4, file);
    int subchunk2_size = size * sizeof(double);
    fwrite(&subchunk2_size, sizeof(int), 1, file);
    
    // Write audio data
    for (int i = 0; i < size; i++) {
        // Convert double to 24-bit integer
        int sample = (int)(buffer[i] *8388607.0); // Scale to 24-bit
        fwrite(&sample, sizeof(int), 1, file); // Writing as int
    }
    
    fclose(file);
}

void apply_hamming_window(double *buffer, int size) {
    for (int i = 0; i < size; i++) {
        buffer[i] *= 0.54 - 0.46 * cos(2 * M_PI * i / (size - 1));
    }
}

int main() {
    double *buffer = (double *)malloc(BUFFER_SIZE * sizeof(double));
    if (!buffer) {
        perror("Failed to allocate memory for buffer");
        return EXIT_FAILURE;
    }

    printf("Generating sine wave...\n");
    generate_sine_wave(buffer, BUFFER_SIZE, FREQUENCY, AMPLITUDE);

    printf("Applying Hamming window...\n");
    apply_hamming_window(buffer, BUFFER_SIZE);

    const char *filename = "sine_wave.wav";
    printf("Saving sine wave to %s...\n", filename);
    save_wav_file(filename, buffer, BUFFER_SIZE);
    
    free(buffer);
    printf("Sine wave generation and saving complete!\n");
    
    return EXIT_SUCCESS;
}