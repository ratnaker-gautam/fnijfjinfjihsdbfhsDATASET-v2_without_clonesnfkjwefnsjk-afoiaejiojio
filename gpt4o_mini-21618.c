//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define DURATION 5 // seconds
#define FREQUENCY 440 // A4 frequency in Hz
#define PI 3.14159265358979323846

void generateSineWave(double frequency, double duration, int sampleRate, double* buffer) {
    int totalSamples = (int)(duration * sampleRate);
    for (int i = 0; i < totalSamples; i++) {
        buffer[i] = sin(2 * PI * frequency * ((double)i / sampleRate));
    }
}

void writeWavHeader(FILE* file, int sampleRate, int totalSamples) {
    int byteRate = sampleRate * sizeof(short);
    fwrite("RIFF", 4, 1, file);
    int chunkSize = 36 + totalSamples * sizeof(short);
    fwrite(&chunkSize, 4, 1, file);
    fwrite("WAVE", 4, 1, file);
    fwrite("fmt ", 4, 1, file);
    int subChunk1Size = 16;
    fwrite(&subChunk1Size, 4, 1, file);
    short audioFormat = 1; // PCM
    fwrite(&audioFormat, 2, 1, file);
    short numChannels = 1; // mono
    fwrite(&numChannels, 2, 1, file);
    fwrite(&sampleRate, 4, 1, file);
    fwrite(&byteRate, 4, 1, file);
    short blockAlign = sizeof(short);
    fwrite(&blockAlign, 2, 1, file);
    short bitsPerSample = 16; // 16 bits
    fwrite(&bitsPerSample, 2, 1, file);
    fwrite("data", 4, 1, file);
    int dataSize = totalSamples * sizeof(short);
    fwrite(&dataSize, 4, 1, file);
}

void normalizeAudio(double* buffer, int totalSamples, double* normalizedBuffer) {
    double maxAmplitude = 0;
    for (int i = 0; i < totalSamples; i++) {
        if (fabs(buffer[i]) > maxAmplitude) {
            maxAmplitude = fabs(buffer[i]);
        }
    }
    
    for (int i = 0; i < totalSamples; i++) {
        normalizedBuffer[i] = (buffer[i] / maxAmplitude) * 32767; // scale to int16_t max value
    }
}

void saveAudioToWav(const char* filename, double* buffer, int totalSamples, int sampleRate) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        perror("Could not open file for writing");
        exit(EXIT_FAILURE);
    }

    writeWavHeader(file, sampleRate, totalSamples);
    
    short* int16Buffer = (short*)malloc(totalSamples * sizeof(short));
    if (!int16Buffer) {
        perror("Could not allocate memory for audio buffer");
        fclose(file);
        exit(EXIT_FAILURE);
    }
    
    normalizeAudio(buffer, totalSamples, int16Buffer);
    fwrite(int16Buffer, sizeof(short), totalSamples, file);
    
    free(int16Buffer);
    fclose(file);
}

int main() {
    int totalSamples = SAMPLE_RATE * DURATION;
    double* sineWaveBuffer = (double*)malloc(totalSamples * sizeof(double));
    
    if (!sineWaveBuffer) {
        perror("Could not allocate memory for sine wave buffer");
        return EXIT_FAILURE;
    }
    
    generateSineWave(FREQUENCY, DURATION, SAMPLE_RATE, sineWaveBuffer);
    
    saveAudioToWav("sine_wave.wav", sineWaveBuffer, totalSamples, SAMPLE_RATE);
    
    free(sineWaveBuffer);
    
    printf("Sine wave audio file 'sine_wave.wav' generated successfully.\n");
    return EXIT_SUCCESS;
}