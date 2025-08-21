//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define SAMPLE_RATE 44100
#define FREQUENCY 440.0
#define DURATION 5.0
#define BUFFER_SIZE (SAMPLE_RATE * DURATION)

void generateSineWave(double *buffer, int length, double frequency) {
    for (int i = 0; i < length; i++) {
        buffer[i] = sin(2 * M_PI * frequency * i / SAMPLE_RATE);
    }
}

void addEcho(double *buffer, int length, double decay) {
    double *temp = (double *)malloc(length * sizeof(double));
    for (int i = 0; i < length; i++) {
        temp[i] = buffer[i];
        if (i > 1000) { // 1000 samples delay for echo
            temp[i] += decay * buffer[i - 1000];
        }
    }
    for (int i = 0; i < length; i++) {
        buffer[i] = temp[i];
    }
    free(temp);
}

void applyReverb(double *buffer, int length) {
    double decay = 0.5; // Decay factor for reverb
    for (int i = 0; i < length; i++) {
        buffer[i] *= decay;
        if (i > 500) {
            buffer[i] += 0.3 * buffer[i - 500];
        }
    }
}

void saveWavFile(const char *filename, double *buffer, int length) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error opening file for writing\n");
        return;
    }

    // WAV header
    fwrite("RIFF", 4, 1, file);
    long fileSize = 36 + length * sizeof(short);
    fwrite(&fileSize, sizeof(long), 1, file);
    fwrite("WAVE", 4, 1, file);
    fwrite("fmt ", 4, 1, file);
    long formatSize = 16;
    fwrite(&formatSize, sizeof(long), 1, file);
    short audioFormat = 1;
    fwrite(&audioFormat, sizeof(short), 1, file);
    short numChannels = 1;
    fwrite(&numChannels, sizeof(short), 1, file);
    long sampleRate = SAMPLE_RATE;
    fwrite(&sampleRate, sizeof(long), 1, file);
    long byteRate = SAMPLE_RATE * numChannels * sizeof(short);
    fwrite(&byteRate, sizeof(long), 1, file);
    short blockAlign = numChannels * sizeof(short);
    fwrite(&blockAlign, sizeof(short), 1, file);
    short bitsPerSample = 16;
    fwrite(&bitsPerSample, sizeof(short), 1, file);
    fwrite("data", 4, 1, file);
    long dataSize = length * sizeof(short);
    fwrite(&dataSize, sizeof(long), 1, file);

    // Write the samples
    for (int i = 0; i < length; i++) {
        short sample = (short)(buffer[i] * 32767);
        fwrite(&sample, sizeof(short), 1, file);
    }

    fclose(file);
}

void dreamInDigital() {
    double *buffer = (double *)malloc(BUFFER_SIZE * sizeof(double));
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }
    
    generateSineWave(buffer, BUFFER_SIZE, FREQUENCY);
    addEcho(buffer, BUFFER_SIZE, 0.6);
    applyReverb(buffer, BUFFER_SIZE);
    
    saveWavFile("surreal_song.wav", buffer, BUFFER_SIZE);
    
    free(buffer);
    printf("The digital reverie has been captured in 'surreal_song.wav'.\n");
}

int main() {
    printf("In the land of digital sound, we shall orchestrate a symphony.\n");
    dreamInDigital();
    printf("As shadows dance, the echoes linger in the corridors of time.\n");
    return 0;
}