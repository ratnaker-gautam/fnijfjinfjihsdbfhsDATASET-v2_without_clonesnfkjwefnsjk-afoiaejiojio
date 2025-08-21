//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sndfile.h>

#define SAMPLE_RATE 44100
#define DURATION 5
#define PI 3.14159265

void generateSineWave(double frequency, double amplitude, double *buffer, int numSamples) {
    for (int i = 0; i < numSamples; i++) {
        buffer[i] = amplitude * sin(2 * PI * frequency * ((double)i / SAMPLE_RATE));
    }
}

void applyGain(double *buffer, int numSamples, double gain) {
    for (int i = 0; i < numSamples; i++) {
        buffer[i] *= gain;
    }
}

void writeToFile(const char *filename, double *buffer, int numSamples) {
    SNDFILE *outfile;
    SF_INFO sfinfo;

    sfinfo.frames = numSamples;
    sfinfo.samplerate = SAMPLE_RATE;
    sfinfo.channels = 1; // Mono
    sfinfo.format = SF_FORMAT_WAV | SF_FORMAT_PCM_16;

    outfile = sf_open(filename, SFM_WRITE, &sfinfo);
    if (!outfile) {
        fprintf(stderr, "Error opening output file.\n");
        exit(1);
    }

    sf_write_double(outfile, buffer, numSamples);
    sf_close(outfile);
}

void normalizeVolume(double *buffer, int numSamples) {
    double max = buffer[0];
    for (int i = 1; i < numSamples; i++) {
        if (fabs(buffer[i]) > fabs(max)) {
            max = fabs(buffer[i]);
        }
    }
    if (max > 0) {
        double gain = 1.0 / max;
        applyGain(buffer, numSamples, gain);
    }
}

void applyLowPassFilter(double *buffer, int numSamples, double cutoffFrequency) {
    double rc = 1.0 / (cutoffFrequency * 2 * PI);
    double dt = 1.0 / SAMPLE_RATE;
    double alpha = dt / (rc + dt);
    double previousSample = 0.0;

    for (int i = 0; i < numSamples; i++) {
        buffer[i] = previousSample + (alpha * (buffer[i] - previousSample));
        previousSample = buffer[i];
    }
}

int main() {
    // Settings for our audio
    double frequency = 440.0; // A4
    double amplitude = 0.5; // Volume
    int numSamples = SAMPLE_RATE * DURATION;

    // Allocate buffer for audio data
    double *buffer = (double *)malloc(numSamples * sizeof(double));
    if (buffer == NULL) {
        fprintf(stderr, "Error allocating memory.\n");
        return 1;
    }

    // Generate a sine wave
    printf("Generating a sine wave...\n");
    generateSineWave(frequency, amplitude, buffer, numSamples);

    // Normalize volume
    printf("Normalizing volume...\n");
    normalizeVolume(buffer, numSamples);

    // Apply a low-pass filter
    double cutoffFrequency = 3000.0; // 3 kHz
    printf("Applying low-pass filter with cutoff frequency of %.1f Hz...\n", cutoffFrequency);
    applyLowPassFilter(buffer, numSamples, cutoffFrequency);

    // Write audio data to a WAV file
    const char *outputFileName = "output.wav";
    printf("Writing output to %s...\n", outputFileName);
    writeToFile(outputFileName, buffer, numSamples);

    // Clean up
    free(buffer);
    printf("Audio processing complete. Check output.wav for the result.\n");

    return 0;
}