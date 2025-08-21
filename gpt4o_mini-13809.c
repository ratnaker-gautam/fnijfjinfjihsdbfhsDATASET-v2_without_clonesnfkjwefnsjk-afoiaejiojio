//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define SAMPLE_RATE 44100  // Samples per second
#define DURATION 5         // Duration in seconds
#define FREQUENCY 440.0    // Frequency of the sine wave (A4 note)
#define PI 3.14159265358979323846

// Function to generate a sine wave
void generate_sine_wave(double *buffer, int length, double frequency, int sample_rate) {
    for (int i = 0; i < length; i++) {
        buffer[i] = sin(2.0 * PI * frequency * ((double)i / sample_rate));
    }
}

// Function to write wave file header
void write_wav_header(FILE *file, int sample_rate, int bits_per_sample, int num_samples) {
    int byte_rate = sample_rate * num_samples * bits_per_sample / 8;
    int chunk_size = 36 + num_samples * bits_per_sample / 8;

    fwrite("RIFF", 1, 4, file);
    fwrite(&chunk_size, 4, 1, file);
    fwrite("WAVE", 1, 4, file);
    fwrite("fmt ", 1, 4, file);
    
    int fmt_chunk_size = 16;
    short audio_format = 1; // PCM
    short num_channels = 1; // Mono
    fwrite(&fmt_chunk_size, 4, 1, file);
    fwrite(&audio_format, 2, 1, file);
    fwrite(&num_channels, 2, 1, file);
    fwrite(&sample_rate, 4, 1, file);
    fwrite(&byte_rate, 4, 1, file);
    short block_align = num_channels * bits_per_sample / 8;
    fwrite(&block_align, 2, 1, file);
    fwrite(&bits_per_sample, 2, 1, file);
    fwrite("data", 1, 4, file);
    fwrite(&num_samples, 4, 1, file);
}

int main() {
    // Calculate total samples
    int total_samples = SAMPLE_RATE * DURATION;
    double *buffer = (double *)malloc(total_samples * sizeof(double));
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    // Generate the sine wave
    generate_sine_wave(buffer, total_samples, FREQUENCY, SAMPLE_RATE);

    // Open file to save the WAV
    FILE *file = fopen("sine_wave.wav", "wb");
    if (!file) {
        fprintf(stderr, "Failed to open file!\n");
        free(buffer);
        return EXIT_FAILURE;
    }

    // Write the WAV header
    write_wav_header(file, SAMPLE_RATE, 16, total_samples * sizeof(short));

    // Write samples to the WAV file
    for (int i = 0; i < total_samples; i++) {
        short int sample_value = (short)(buffer[i] * 32767); // Scale to 16-bit PCM
        fwrite(&sample_value, sizeof(short), 1, file);
    }

    // Clean up
    fclose(file);
    free(buffer);
    printf("WAV file 'sine_wave.wav' created with a frequency of %.1f Hz.\n", FREQUENCY);

    // Play sound (for Linux only)
    printf("Now playing the generated sound...\n");
    system("aplay sine_wave.wav");

    return EXIT_SUCCESS;
}