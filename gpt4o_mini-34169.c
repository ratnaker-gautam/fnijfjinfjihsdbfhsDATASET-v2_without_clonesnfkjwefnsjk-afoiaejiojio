//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sndfile.h>

#define SAMPLE_RATE 44100
#define DURATION 5 // duration in seconds
#define AMPLITUDE 0.5

void generate_sine_wave(float *buffer, int num_samples, float frequency) {
    for (int i = 0; i < num_samples; i++) {
        buffer[i] = AMPLITUDE * sinf((2 * M_PI * frequency * i) / SAMPLE_RATE);
    }
}

void apply_tremolo(float *buffer, int num_samples, float frequency, float depth) {
    for (int i = 0; i < num_samples; i++) {
        float modulation = (1 - depth) + depth * sinf((2 * M_PI * frequency * i) / SAMPLE_RATE);
        buffer[i] *= modulation;
    }
}

void write_to_file(const char *filename, float *buffer, int num_samples) {
    SF_INFO sfinfo;
    sfinfo.frames = num_samples;
    sfinfo.samplerate = SAMPLE_RATE;
    sfinfo.channels = 1;
    sfinfo.format = SF_FORMAT_WAV | SF_FORMAT_PCM_16;

    SNDFILE *outfile = sf_open(filename, SFM_WRITE, &sfinfo);
    if (!outfile) {
        fprintf(stderr, "Error opening output file: %s\n", sf_strerror(NULL));
        exit(EXIT_FAILURE);
    }

    sf_write_float(outfile, buffer, num_samples);
    sf_close(outfile);
}

int main() {
    int num_samples = SAMPLE_RATE * DURATION;
    float *buffer = (float *)malloc(num_samples * sizeof(float));

    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    float frequency = 440.0; // Frequency in Hz (A4 Note)
    generate_sine_wave(buffer, num_samples, frequency);

    float tremolo_frequency = 5.0; // Frequency of tremolo in Hz
    float tremolo_depth = 0.5; // Depth of the tremolo effect
    apply_tremolo(buffer, num_samples, tremolo_frequency, tremolo_depth);

    write_to_file("output.wav", buffer, num_samples);

    free(buffer);
    printf("Audio processing complete. File written as 'output.wav'.\n");
    return EXIT_SUCCESS;
}