//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sndfile.h>

#define SAMPLE_RATE 44100
#define MAX_VOLUME 32767
#define PI 3.14159265358979323846

// Function to generate a sine wave
void generateSineWave(double frequency, double duration, short* buffer, int sampleCount) {
    for (int i = 0; i < sampleCount; i++) {
        buffer[i] = (short)(MAX_VOLUME * sin(2 * PI * frequency * ((double)i / SAMPLE_RATE)));
    }
}

// Function to apply a simple volume control
void applyVolume(short* buffer, int sampleCount, double volume) {
    for (int i = 0; i < sampleCount; i++) {
        buffer[i] = (short)(buffer[i] * volume);
        if (buffer[i] > MAX_VOLUME) {
            buffer[i] = MAX_VOLUME;
        } else if (buffer[i] < -MAX_VOLUME) {
            buffer[i] = -MAX_VOLUME;
        }
    }
}

// Function to write audio data to a file
int writeAudioFile(const char* filename, short* buffer, int sampleCount) {
    SF_INFO sfinfo;
    memset(&sfinfo, 0, sizeof(sfinfo));
    sfinfo.samplerate = SAMPLE_RATE;
    sfinfo.channels = 1;
    sfinfo.format = SF_FORMAT_WAV | SF_FORMAT_PCM_16;

    SNDFILE* outfile = sf_open(filename, SFM_WRITE, &sfinfo);
    if (outfile == NULL) {
        fprintf(stderr, "Error opening output file: %s\n", sf_strerror(NULL));
        return -1;
    }

    sf_writef_short(outfile, buffer, sampleCount);
    sf_close(outfile);
    return 0;
}

// Function to apply a simple fade in effect
void applyFadeIn(short* buffer, int sampleCount, double fadeDuration) {
    int fadeSamples = (int)(fadeDuration * SAMPLE_RATE);
    for (int i = 0; i < fadeSamples && i < sampleCount; i++) {
        double fade = (double)i / fadeSamples;
        buffer[i] = (short)(buffer[i] * fade);
    }
}

// Function to apply a simple fade out effect
void applyFadeOut(short* buffer, int sampleCount, double fadeDuration) {
    int fadeSamples = (int)(fadeDuration * SAMPLE_RATE);
    for (int i = sampleCount - fadeSamples; i < sampleCount; i++) {
        if (i >= 0) {
            double fade = (double)(sampleCount - i) / fadeSamples;
            buffer[i] = (short)(buffer[i] * fade);
        }
    }
}

int main() {
    double frequency = 440.0; // A4 note
    double duration = 5.0;     // 5 seconds long
    int sampleCount = (int)(duration * SAMPLE_RATE);
    
    // Allocate memory for the audio buffer
    short* buffer = malloc(sampleCount * sizeof(short));
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return -1;
    }

    // Generate a sine wave
    generateSineWave(frequency, duration, buffer, sampleCount);
    
    // Apply effects
    applyVolume(buffer, sampleCount, 0.8);  // Set volume to 80%
    applyFadeIn(buffer, sampleCount, 1.0);  // 1 second fade-in
    applyFadeOut(buffer, sampleCount, 1.0); // 1 second fade-out

    // Write to output file
    if (writeAudioFile("output.wav", buffer, sampleCount) != 0) {
        free(buffer);
        return -1;
    }

    // Free allocated memory
    free(buffer);
    printf("Audio processing completed successfully! Output file: output.wav\n");
    return 0;
}