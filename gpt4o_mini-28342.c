//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define DURATION 5.0
#define FREQUENCY 440.0 // Frequency of A4

void generate_sine_wave(double amplitude, double frequency, double duration, double sample_rate, double *buffer, int buffer_size) {
    for (int i = 0; i < buffer_size; i++) {
        double time = i / sample_rate;
        buffer[i] = amplitude * sin(2.0 * M_PI * frequency * time);
    }
}

void write_wav_header(FILE *file, int sample_rate, int num_samples) {
    // Write the WAV file header
    fwrite("RIFF", 1, 4, file);
    int chunk_size = 36 + num_samples * sizeof(short);
    fwrite(&chunk_size, sizeof(chunk_size), 1, file);
    fwrite("WAVE", 1, 4, file);
    fwrite("fmt ", 1, 4, file);
    int fmt_chunk_size = 16;
    fwrite(&fmt_chunk_size, sizeof(fmt_chunk_size), 1, file);
    short audio_format = 1; // PCM
    fwrite(&audio_format, sizeof(audio_format), 1, file);
    short num_channels = 1; // Mono
    fwrite(&num_channels, sizeof(num_channels), 1, file);
    fwrite(&sample_rate, sizeof(sample_rate), 1, file);
    int byte_rate = sample_rate * num_channels * sizeof(short);
    fwrite(&byte_rate, sizeof(byte_rate), 1, file);
    short block_align = num_channels * sizeof(short);
    fwrite(&block_align, sizeof(block_align), 1, file);
    short bits_per_sample = 16; // 16 bits
    fwrite(&bits_per_sample, sizeof(bits_per_sample), 1, file);
    fwrite("data", 1, 4, file);
    int data_size = num_samples * sizeof(short);
    fwrite(&data_size, sizeof(data_size), 1, file);
}

void write_samples(FILE *file, double *buffer, int num_samples) {
    for (int i = 0; i < num_samples; i++) {
        short sample = (short)(buffer[i] * 32767); // Scale to int16 range
        fwrite(&sample, sizeof(sample), 1, file);
    }
}

int main() {
    int num_samples = (int)(SAMPLE_RATE * DURATION);
    double *buffer = malloc(num_samples * sizeof(double));
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    generate_sine_wave(0.5, FREQUENCY, DURATION, SAMPLE_RATE, buffer, num_samples);

    FILE *file = fopen("sine_wave.wav", "wb");
    if (!file) {
        fprintf(stderr, "File opening failed\n");
        free(buffer);
        return 1;
    }

    write_wav_header(file, SAMPLE_RATE, num_samples);
    write_samples(file, buffer, num_samples);

    fclose(file);
    free(buffer);

    printf("Sine wave audio file 'sine_wave.wav' generated successfully!\n");
    return 0;
}