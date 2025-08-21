//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sndfile.h>

#define PI 3.14159265358979323846

// Low-pass filter parameters
typedef struct {
    double alpha;  // Smoothing factor
    double prevSample;  // Previous output sample
} LowPassFilter;

// Initialize the low-pass filter
void initFilter(LowPassFilter* filter, double cutoff, double sampleRate) {
    filter->alpha = exp(-2.0 * PI * cutoff / sampleRate);
    filter->prevSample = 0.0;
}

// Apply the low-pass filter
double applyFilter(LowPassFilter* filter, double sample) {
    double output = filter->alpha * filter->prevSample + (1.0 - filter->alpha) * sample;
    filter->prevSample = output;
    return output;
}

// Process WAV file
void processWavFile(const char* inputFileName, const char* outputFileName, double cutoff) {
    SF_INFO sfInfo;
    SNDFILE* infile = sf_open(inputFileName, SFM_READ, &sfInfo);
    if (!infile) {
        fprintf(stderr, "Could not open input file: %s\n", sf_strerror(NULL));
        return;
    }

    SNDFILE* outfile = sf_open(outputFileName, SFM_WRITE, &sfInfo);
    if (!outfile) {
        fprintf(stderr, "Could not open output file: %s\n", sf_strerror(NULL));
        sf_close(infile);
        return;
    }

    LowPassFilter filter;
    initFilter(&filter, cutoff, sfInfo.samplerate);

    double* buffer = (double*)malloc(sfInfo.frames * sfInfo.channels * sizeof(double));
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed.\n");
        sf_close(infile);
        sf_close(outfile);
        return;
    }

    // Read from the input file, filter the samples, and write to the output file
    sf_count_t readCount;
    while ((readCount = sf_readf_double(infile, buffer, 1024)) > 0) {
        for (sf_count_t i = 0; i < readCount * sfInfo.channels; i++) {
            buffer[i] = applyFilter(&filter, buffer[i]);
        }
        sf_writef_double(outfile, buffer, readCount);
    }

    // Clean up
    free(buffer);
    sf_close(infile);
    sf_close(outfile);
}

// Main function
int main(int argc, char* argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input.wav> <output.wav> <cutoff_frequency>\n", argv[0]);
        return 1;
    }

    const char* inputFileName = argv[1];
    const char* outputFileName = argv[2];
    double cutoff = atof(argv[3]);

    processWavFile(inputFileName, outputFileName, cutoff);

    printf("Processing complete! Filtered output saved to %s\n", outputFileName);
    return 0;
}