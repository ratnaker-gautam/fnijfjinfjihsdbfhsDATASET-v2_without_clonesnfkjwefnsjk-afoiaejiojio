//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define PI 3.14159265358979323846
#define MAX_SAMPLES 44100

// Function prototypes
void generate_sine_wave(double frequency, double duration, double *buffer);
void write_wave_file(const char *filename, double *buffer, int num_samples);
void normalize_wave(double *buffer, int num_samples);

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <frequency> <duration> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    // Read parameters
    double frequency = atof(argv[1]);
    double duration = atof(argv[2]);
    const char *output_file = argv[3];

    if (frequency <= 0 || duration <= 0) {
        printf("Frequency and duration must be positive values.\n");
        return EXIT_FAILURE;
    }

    int num_samples = (int)(SAMPLE_RATE * duration);
    if (num_samples > MAX_SAMPLES) {
        printf("Duration is too long! Max duration is %f seconds.\n", (double)MAX_SAMPLES / SAMPLE_RATE);
        return EXIT_FAILURE;
    }

    double *buffer = (double *)malloc(num_samples * sizeof(double));
    if (buffer == NULL) {
        perror("Failed to allocate memory for audio buffer");
        return EXIT_FAILURE;
    }

    // Generate sine wave
    generate_sine_wave(frequency, duration, buffer);
    normalize_wave(buffer, num_samples);

    // Write to WAV file
    write_wave_file(output_file, buffer, num_samples);

    // Cleanup
    free(buffer);
    printf("Wave file generated: %s\n", output_file);
    return EXIT_SUCCESS;
}

// Function to generate a sine wave
void generate_sine_wave(double frequency, double duration, double *buffer) {
    int num_samples = (int)(SAMPLE_RATE * duration);
    double sample_period = 1.0 / SAMPLE_RATE;
    
    for (int i = 0; i < num_samples; i++) {
        buffer[i] = sin(2 * PI * frequency * i * sample_period);
    }
}

// Function to write the audio buffer to a WAV file
void write_wave_file(const char *filename, double *buffer, int num_samples) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Could not open file for writing");
        exit(EXIT_FAILURE);
    }

    // Write WAV header
    fwrite("RIFF", 1, 4, file); // ChunkID
    int chunk_size = 36 + num_samples * sizeof(int16_t);
    fwrite(&chunk_size, sizeof(int32_t), 1, file); // ChunkSize
    fwrite("WAVE", 1, 4, file); // Format
    fwrite("fmt ", 1, 4, file); // Subchunk1ID
    int subchunk1_size = 16;
    fwrite(&subchunk1_size, sizeof(int32_t), 1, file); // Subchunk1Size
    int audio_format = 1; // PCM
    fwrite(&audio_format, sizeof(int16_t), 1, file); // AudioFormat
    int num_channels = 1; // Mono
    fwrite(&num_channels, sizeof(int16_t), 1, file); // NumChannels
    fwrite(&(int32_t){SAMPLE_RATE}, sizeof(int32_t), 1, file); // SampleRate
    int byte_rate = SAMPLE_RATE * num_channels * sizeof(int16_t);
    fwrite(&byte_rate, sizeof(int32_t), 1, file); // ByteRate
    int block_align = num_channels * sizeof(int16_t);
    fwrite(&block_align, sizeof(int16_t), 1, file); // BlockAlign
    int bits_per_sample = 16;
    fwrite(&bits_per_sample, sizeof(int16_t), 1, file); // BitsPerSample
    fwrite("data", 1, 4, file); // Subchunk2ID
    int subchunk2_size = num_samples * sizeof(int16_t);
    fwrite(&subchunk2_size, sizeof(int32_t), 1, file); // Subchunk2Size

    // Write audio samples
    for (int i = 0; i < num_samples; i++) {
        int16_t sample = (int16_t)(buffer[i] * 32767); // Scale to PCM format
        fwrite(&sample, sizeof(int16_t), 1, file);
    }

    fclose(file);
}

// Function to normalize the wave
void normalize_wave(double *buffer, int num_samples) {
    double max_value = 0.0;
    
    for (int i = 0; i < num_samples; i++) {
        if (fabs(buffer[i]) > max_value) {
            max_value = fabs(buffer[i]);
        }
    }

    if (max_value > 0.0) {
        for (int i = 0; i < num_samples; i++) {
            buffer[i] /= max_value; // Normalize buffer
        }
    }
}