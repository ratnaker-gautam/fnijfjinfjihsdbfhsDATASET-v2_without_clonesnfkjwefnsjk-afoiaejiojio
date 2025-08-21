//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define DURATION 5
#define PI 3.14159265358979323846
#define FREQUENCY 440.0 // Frequency for the sine wave (A4 note)

// Function to generate a sine wave
void generateSineWave(float *buffer, int sampleCount, float frequency) {
    for (int i = 0; i < sampleCount; i++) {
        buffer[i] = (float)sin(2 * PI * frequency * (i / (float)SAMPLE_RATE));
    }
}

// Function to perform simple audio processing - gain adjustment
void applyGain(float *buffer, int sampleCount, float gain) {
    for (int i = 0; i < sampleCount; i++) {
        buffer[i] *= gain;
    }
}

// Function to save the audio data to a WAV file
void saveWAV(const char *filename, float *buffer, int sampleCount) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Could not open file for writing");
        exit(EXIT_FAILURE);
    }

    // Write WAV header
    fwrite("RIFF", 1, 4, file);
    int fileSize = 36 + sampleCount * sizeof(float);
    fwrite(&fileSize, sizeof(fileSize), 1, file);
    fwrite("WAVEfmt ", 1, 8, file);
    
    int formatSize = 16;
    fwrite(&formatSize, sizeof(formatSize), 1, file);
    short audioFormat = 3; // Float
    fwrite(&audioFormat, sizeof(audioFormat), 1, file);
    short channels = 1; // Mono
    fwrite(&channels, sizeof(channels), 1, file);
    int sampleRate = SAMPLE_RATE;
    fwrite(&sampleRate, sizeof(sampleRate), 1, file);
    int byteRate = SAMPLE_RATE * channels * sizeof(float);
    fwrite(&byteRate, sizeof(byteRate), 1, file);
    short blockAlign = channels * sizeof(float);
    fwrite(&blockAlign, sizeof(blockAlign), 1, file);
    short bitsPerSample = 32; // 32-bit float
    fwrite(&bitsPerSample, sizeof(bitsPerSample), 1, file);
    fwrite("data", 1, 4, file);

    int dataSize = sampleCount * sizeof(float);
    fwrite(&dataSize, sizeof(dataSize), 1, file);
    fwrite(buffer, sizeof(float), sampleCount, file);

    fclose(file);
}

// Main function
int main() {
    int sampleCount = SAMPLE_RATE * DURATION; // Total number of samples
    float *buffer = (float *)malloc(sampleCount * sizeof(float)); // Allocate memory for the audio buffer

    if (buffer == NULL) {
        perror("Failed to allocate memory for audio buffer");
        return EXIT_FAILURE;
    }

    // Generate a sine wave
    generateSineWave(buffer, sampleCount, FREQUENCY);
    
    // Apply gain
    float gain = 0.5; // Reduce volume by half
    applyGain(buffer, sampleCount, gain);

    // Save to WAV file
    const char *filename = "sine_wave.wav";
    saveWAV(filename, buffer, sampleCount);
    
    printf("Sine wave generated and saved to: %s\n", filename);

    // Clean up
    free(buffer);
    return 0;
}