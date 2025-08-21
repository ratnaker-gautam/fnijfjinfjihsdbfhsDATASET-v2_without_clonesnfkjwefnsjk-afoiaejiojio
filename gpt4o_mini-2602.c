//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sndfile.h>

#define SAMPLE_RATE 44100    // Sample rate for audio files
#define BUFFER_SIZE 1024      // Buffer size for audio processing
#define FREQUENCY 440.0       // Frequency of the sine wave (A4)
#define AMPLITUDE 0.5         // Amplitude of the sine wave

typedef struct {
    float left;
    float right;
} StereoSample;

void generateSineWave(StereoSample *buffer, int numSamples, float frequency, float amplitude) {
    for (int i = 0; i < numSamples; ++i) {
        float time = (float)i / SAMPLE_RATE;
        buffer[i].left = amplitude * sinf(2.0f * M_PI * frequency * time);
        buffer[i].right = amplitude * sinf(2.0f * M_PI * frequency * time);
    }
}

void applyGain(StereoSample *buffer, int numSamples, float gain) {
    for (int i = 0; i < numSamples; ++i) {
        buffer[i].left *= gain;
        buffer[i].right *= gain;
    }
}

void writeToFile(const char *filename, StereoSample *buffer, int numSamples) {
    SF_INFO sfinfo;
    sfinfo.format = SF_FORMAT_FLAC | SF_FORMAT_PCM_16;
    sfinfo.channels = 2;
    sfinfo.samplerate = SAMPLE_RATE;

    SNDFILE *outfile = sf_open(filename, SFM_WRITE, &sfinfo);
    if (!outfile) {
        fprintf(stderr, "Error opening output file: %s\n", sf_strerror(NULL));
        exit(EXIT_FAILURE);
    }

    sf_count_t numFrames = sf_writef_float(outfile, (float *)buffer, numSamples);
    if (numFrames != numSamples) {
        fprintf(stderr, "Error writing to file.\n");
    }

    sf_close(outfile);
}

int main() {
    int numSamples = BUFFER_SIZE;
    StereoSample *buffer = (StereoSample *)malloc(sizeof(StereoSample) * numSamples);
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }
    
    printf("Generating sine wave at %.2f Hz...\n", FREQUENCY);
    generateSineWave(buffer, numSamples, FREQUENCY, AMPLITUDE);

    float gain = 0.8; // Set gain level
    printf("Applying gain of %.2f...\n", gain);
    applyGain(buffer, numSamples, gain);

    const char *filename = "output.flac";
    printf("Writing output to %s...\n", filename);
    writeToFile(filename, buffer, numSamples);

    printf("Audio processing completed successfully!\n");

    free(buffer);
    return EXIT_SUCCESS;
}