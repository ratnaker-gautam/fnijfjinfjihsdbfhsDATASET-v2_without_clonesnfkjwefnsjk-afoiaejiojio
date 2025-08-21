//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <sndfile.h>

#define SAMPLE_RATE 44100
#define FREQ 440.0   // Frequency of the note (A4)
#define DURATION 2.0 // Duration in seconds
#define AMPLITUDE 0.5 // Amplitude of the wave

// Function to generate a sine wave
void generateSineWave(double *buffer, int samples, double frequency, double amplitude) {
    for (int i = 0; i < samples; i++) {
        buffer[i] = amplitude * sin((2.0 * M_PI * frequency * i) / SAMPLE_RATE);
    }
}

// Function to save the audio buffer to a file
void saveToFile(const char *filename, double *buffer, int samples) {
    SF_INFO sfinfo;
    sfinfo.samplerate = SAMPLE_RATE;
    sfinfo.frames = samples;
    sfinfo.channels = 1; // mono
    sfinfo.format = SF_FORMAT_WAV | SF_FORMAT_FLOAT;

    SNDFILE *outfile = sf_open(filename, SFM_WRITE, &sfinfo);
    if (!outfile) {
        fprintf(stderr, "Error opening output file: %s\n", sf_strerror(NULL));
        exit(1);
    }

    sf_writef_float(outfile, buffer, samples);
    sf_close(outfile);
}

// Main function
int main(int argc, char *argv[]) {
    int samples = (int)(SAMPLE_RATE * DURATION);
    double *buffer = (double *)malloc(samples * sizeof(double));

    if (!buffer) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    // Generate a sine wave
    generateSineWave(buffer, samples, FREQ, AMPLITUDE);

    // Save the sine wave to a WAV file
    const char *filename = "sine_wave.wav";
    saveToFile(filename, buffer, samples);

    // Clean up
    free(buffer);
    printf("Sine wave generated and saved to '%s'\n", filename);
    return 0;
}