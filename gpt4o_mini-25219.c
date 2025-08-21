//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100 // Sample rate in Hz
#define DURATION 2        // Duration in seconds
#define FREQUENCY 440    // Frequency of signal A4 in Hz
#define PI 3.14159265358979323846

// Function prototypes
void generate_sine_wave(double *buffer, int sample_rate, double frequency, int duration);
void write_wav_file(const char *filename, double *buffer, int sample_rate, int num_samples);

int main() {
    int num_samples = SAMPLE_RATE * DURATION;
    double *buffer = (double *)malloc(num_samples * sizeof(double));
    
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    generate_sine_wave(buffer, SAMPLE_RATE, FREQUENCY, DURATION);
    write_wav_file("sine_wave.wav", buffer, SAMPLE_RATE, num_samples);
    
    free(buffer);
    return 0;
}

void generate_sine_wave(double *buffer, int sample_rate, double frequency, int duration) {
    int num_samples = sample_rate * duration;
    double amplitude = 0.5; // Max amplitude for 16-bit audio
    double phase_increment = (2.0 * PI * frequency) / sample_rate;

    for (int i = 0; i < num_samples; i++) {
        buffer[i] = amplitude * sin(phase_increment * i);
    }
}

void write_wav_file(const char *filename, double *buffer, int sample_rate, int num_samples) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        fprintf(stderr, "Could not open file for writing!\n");
        return;
    }

    // Header information for WAV file
    int byte_rate = sample_rate * sizeof(int16_t);
    int block_align = sizeof(int16_t);
    int data_size = num_samples * sizeof(int16_t);

    // Write the WAV file header
    fprintf(file, "RIFF");
    int chunk_size = 36 + data_size;
    fwrite(&chunk_size, sizeof(int), 1, file);
    fprintf(file, "WAVE");
    
    fprintf(file, "fmt ");
    int subchunk1_size = 16;
    fwrite(&subchunk1_size, sizeof(int), 1, file);
    short audio_format = 1; // PCM
    fwrite(&audio_format, sizeof(short), 1, file);
    short num_channels = 1; // Mono
    fwrite(&num_channels, sizeof(short), 1, file);
    fwrite(&sample_rate, sizeof(int), 1, file);
    fwrite(&byte_rate, sizeof(int), 1, file);
    fwrite(&block_align, sizeof(short), 1, file);
    short bits_per_sample = 16;
    fwrite(&bits_per_sample, sizeof(short), 1, file);

    // Write the data chunk
    fprintf(file, "data");
    fwrite(&data_size, sizeof(int), 1, file);
    
    // Convert floating point buffer to 16-bit integer and write it to the file
    for (int i = 0; i < num_samples; i++) {
        int16_t sample = (int16_t)(buffer[i] * 32767);
        fwrite(&sample, sizeof(int16_t), 1, file);
    }

    fclose(file);
}