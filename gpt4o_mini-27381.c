//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

#define SAMPLE_RATE 44100
#define DURATION 5
#define FREQ 440.0 // Frequency of the sine wave
#define AMPLITUDE 32767 // Maximum amplitude for 16-bit audio
#define PI 3.14159265358979323846

typedef struct {
    uint16_t riff[4]; // "RIFF" in ASCII
    uint32_t fileSize;
    uint16_t wave[4]; // "WAVE" in ASCII
    uint16_t fmt[4];  // "fmt " in ASCII (with space)
    uint32_t fmtLength;
    uint16_t audioFormat;
    uint16_t numChannels;
    uint32_t sampleRate;
    uint32_t byteRate; 
    uint16_t blockAlign;
    uint16_t bitsPerSample;
    uint16_t data[4]; // "data" in ASCII
    uint32_t dataSize;
} WAVHeader;

void generateSineWave(int16_t *buffer, size_t size) {
    for (size_t i = 0; i < size; i++) {
        buffer[i] = (int16_t)(AMPLITUDE * sin(2.0 * PI * FREQ * ((double)i / SAMPLE_RATE)));
    }
}

void lowPassFilter(int16_t *buffer, size_t size, float alpha) {
    int16_t previous = buffer[0];
    for (size_t i = 1; i < size; i++) {
        buffer[i] = (int16_t)(alpha * buffer[i] + (1.0 - alpha) * previous);
        previous = buffer[i];
    }
}

void writeWAV(const char *filename, int16_t *buffer, size_t size) {
    WAVHeader header = {
        {'R', 'I', 'F', 'F'},
        0,  // Placeholder for file size
        {'W', 'A', 'V', 'E'},
        {'f', 'm', 't', ' '},
        16,  // Length of format data
        1,   // PCM format
        1,   // Mono
        SAMPLE_RATE,
        SAMPLE_RATE * sizeof(int16_t),
        sizeof(int16_t),
        16,  // Bits per sample
        {'d', 'a', 't', 'a'},
        (uint32_t)(size * sizeof(int16_t)),
    };

    header.fileSize = sizeof(WAVHeader) - 8 + header.dataSize;

    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Could not open file for writing");
        exit(EXIT_FAILURE);
    }

    fwrite(&header, sizeof(WAVHeader), 1, file);
    fwrite(buffer, sizeof(int16_t), size, file);
    fclose(file);
}

int main() {
    size_t numSamples = SAMPLE_RATE * DURATION;
    int16_t *waveBuffer = (int16_t *)malloc(numSamples * sizeof(int16_t));
    if (!waveBuffer) {
        perror("Failed to allocate memory for wave buffer");
        return EXIT_FAILURE;
    }

    generateSineWave(waveBuffer, numSamples);
    printf("Generated sine wave with frequency %.2f Hz.\n", FREQ);

    float alpha = 0.1; // Low-pass filter constant
    lowPassFilter(waveBuffer, numSamples, alpha);
    printf("Applied low-pass filter with alpha = %.2f.\n", alpha);

    writeWAV("output.wav", waveBuffer, numSamples);
    printf("WAV file written as 'output.wav'.\n");

    free(waveBuffer);
    return EXIT_SUCCESS;
}