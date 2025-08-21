//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define DURATION 5 // Duration in seconds
#define PI 3.14159265358979323846

void generateSineWave(float frequency, float *buffer, int length) {
    for (int i = 0; i < length; i++) {
        buffer[i] = sin(2 * PI * frequency * i / SAMPLE_RATE);
    }
}

void applyGain(float *buffer, int length, float gain) {
    for (int i = 0; i < length; i++) {
        buffer[i] *= gain;
    }
}

void writeWavFile(const char *filename, float *buffer, int length) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Could not open file");
        return;
    }

    // Writing WAV header
    fwrite("RIFF", 1, 4, file);
    int chunkSize = 36 + length * sizeof(float); // 36 + Subchunk2Size
    fwrite(&chunkSize, sizeof(int), 1, file);
    fwrite("WAVE", 1, 4, file);
    fwrite("fmt ", 1, 4, file);
    int subChunk1Size = 16; // for PCM
    fwrite(&subChunk1Size, sizeof(int), 1, file);
    short audioFormat = 1; // PCM
    fwrite(&audioFormat, sizeof(short), 1, file);
    short numChannels = 1; // Mono
    fwrite(&numChannels, sizeof(short), 1, file);
    int sampleRate = SAMPLE_RATE;
    fwrite(&sampleRate, sizeof(int), 1, file);
    int byteRate = SAMPLE_RATE * numChannels * sizeof(float);
    fwrite(&byteRate, sizeof(int), 1, file);
    short blockAlign = numChannels * sizeof(float);
    fwrite(&blockAlign, sizeof(short), 1, file);
    short bitsPerSample = 32; // 32 bits
    fwrite(&bitsPerSample, sizeof(short), 1, file);
    fwrite("data", 1, 4, file);
    
    int subChunk2Size = length * sizeof(float);
    fwrite(&subChunk2Size, sizeof(int), 1, file);

    // Writing audio samples
    fwrite(buffer, sizeof(float), length, file);

    fclose(file);
}

int main() {
    int totalSamples = SAMPLE_RATE * DURATION; // Total samples
    float *buffer = (float *)malloc(totalSamples * sizeof(float));

    if (!buffer) {
        perror("Unable to allocate memory for audio buffer");
        return 1;
    }

    // Generate a sine wave
    float frequency = 440.0f; // A4 note
    generateSineWave(frequency, buffer, totalSamples);

    // Apply gain (volume)
    float gain = 0.5f; // Scale down to prevent clipping
    applyGain(buffer, totalSamples, gain);

    // Write the wave file
    const char *filename = "output.wav";
    writeWavFile(filename, buffer, totalSamples);
    printf("Successfully generated %s\n", filename);

    // Free allocated memory
    free(buffer);
    return 0;
}