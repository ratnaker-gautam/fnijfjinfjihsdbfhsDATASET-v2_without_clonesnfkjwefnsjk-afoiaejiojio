//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define DURATION 2.0
#define FREQUENCY 440.0 // Frequency of the signal (A4)
#define AMPLITUDE 0.5    // Amplitude of the wave
#define NUM_SAMPLES (int)(DURATION * SAMPLE_RATE)

void generate_sine_wave(double *buffer, int num_samples, double frequency, double amplitude) {
    for (int i = 0; i < num_samples; i++) {
        buffer[i] = amplitude * sin((2.0 * M_PI * frequency) * (i / (double)SAMPLE_RATE));
    }
}

void save_to_wav(const char *filename, double *buffer, int num_samples) {
    // WAV header parameters
    int sample_rate = SAMPLE_RATE;
    int byte_rate = sample_rate * sizeof(double);
    short num_channels = 1; // Mono audio
    short bits_per_sample = sizeof(double) * 8;
    int chunk_size = 36 + num_samples * sizeof(double);
    int subchunk2_size = num_samples * sizeof(double);

    // Opening file
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Could not open file for writing");
        return;
    }

    // Writing WAV header
    fwrite("RIFF", 4, 1, file);
    fwrite(&chunk_size, 4, 1, file);
    fwrite("WAVE", 4, 1, file);
    fwrite("fmt ", 4, 1, file);
    int subchunk1_size = 16;
    short audio_format = 3; // IEEE Float
    fwrite(&subchunk1_size, 4, 1, file);
    fwrite(&audio_format, 2, 1, file);
    fwrite(&num_channels, 2, 1, file);
    fwrite(&sample_rate, 4, 1, file);
    fwrite(&byte_rate, 4, 1, file);
    short block_align = num_channels * (bits_per_sample / 8);
    fwrite(&block_align, 2, 1, file);
    fwrite(&bits_per_sample, 2, 1, file);
    fwrite("data", 4, 1, file);
    fwrite(&subchunk2_size, 4, 1, file);

    // Writing audio samples
    for (int i = 0; i < num_samples; i++) {
        fwrite(&buffer[i], sizeof(double), 1, file);
    }

    // Closing file
    fclose(file);
}

int main() {
    double *sound_buffer = (double *)malloc(NUM_SAMPLES * sizeof(double));
    if (sound_buffer == NULL) {
        perror("Failed to allocate memory for the sound buffer");
        return EXIT_FAILURE;
    }

    generate_sine_wave(sound_buffer, NUM_SAMPLES, FREQUENCY, AMPLITUDE);
    save_to_wav("sine_wave.wav", sound_buffer, NUM_SAMPLES);

    free(sound_buffer);
    printf("Sine wave generated and saved to sine_wave.wav\n");
    return EXIT_SUCCESS;
}