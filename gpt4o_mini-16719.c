//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265
#define SAMPLE_RATE 44100
#define FREQ 440      // Frequency of signal (A4)

void generate_sine_wave(double *buffer, int size, double frequency) {
    for (int i = 0; i < size; i++) {
        buffer[i] = sin(2 * PI * frequency * i / SAMPLE_RATE);
    }
}

void apply_gain(double *buffer, int size, double gain) {
    for (int i = 0; i < size; i++) {
        buffer[i] *= gain;
    }
}

void add_echo(double *buffer, int size, double delay, double feedback) {
    int delay_samples = (int)(delay * SAMPLE_RATE);
    for (int i = delay_samples; i < size; i++) {
        buffer[i] += feedback * buffer[i - delay_samples];
    }
}

void normalize(double *buffer, int size) {
    double max_val = 0.0;
    for (int i = 0; i < size; i++) {
        if (fabs(buffer[i]) > max_val) {
            max_val = fabs(buffer[i]);
        }
    }
    if (max_val != 0) {
        for (int i = 0; i < size; i++) {
            buffer[i] /= max_val;
        }
    }
}

void save_to_wav(const char *filename, double *buffer, int size) {
    FILE *file = fopen(filename, "wb");
    if(!file) {
        fprintf(stderr, "Could not open file %s for writing\n", filename);
        exit(1);
    }

    // WAV file header
    fwrite("RIFF", 1, 4, file);
    int chunk_size = 36 + size * sizeof(double);
    fwrite(&chunk_size, 4, 1, file);
    fwrite("WAVE", 1, 4, file);
    fwrite("fmt ", 1, 4, file);
    int subchunk1_size = 16;
    fwrite(&subchunk1_size, 4, 1, file);
    short audio_format = 3; // 32-bit float
    fwrite(&audio_format, 2, 1, file);
    short num_channels = 1; // mono
    fwrite(&num_channels, 2, 1, file);
    fwrite(&(int){SAMPLE_RATE}, 4, 1, file);
    fwrite(&(int){SAMPLE_RATE * sizeof(double)}, 4, 1, file);
    short bits_per_sample = 32;    // bits per sample
    fwrite(&bits_per_sample, 2, 1, file);
    fwrite("data", 1, 4, file);
    int data_size = size * sizeof(double);
    fwrite(&data_size, 4, 1, file);
    fwrite(buffer, sizeof(double), size, file);
    fclose(file);
}

int main() {
    int duration = 5; // duration in seconds
    int size = SAMPLE_RATE * duration;
    double *buffer = (double *)malloc(size * sizeof(double));
    
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    // Generate sine wave
    generate_sine_wave(buffer, size, FREQ);
    
    // Apply gain
    double gain = 0.5;
    apply_gain(buffer, size, gain);
    
    // Add echo effect
    double delay = 0.25; // delay in seconds
    double feedback = 0.5; // feedback level
    add_echo(buffer, size, delay, feedback);
    
    // Normalize audio
    normalize(buffer, size);
    
    // Save to WAV file
    save_to_wav("output.wav", buffer, size);
    
    // Cleanup
    free(buffer);
    printf("Process completed, output saved to output.wav\n");
    return 0;
}