//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sndfile.h>

#define SAMPLE_RATE 44100
#define DURATION 5.0
#define FREQUENCY 440.0 // Frequency of A4 note

void generate_sine_wave(double frequency, double duration, double *buffer, int sample_rate) {
    for (int i = 0; i < (int)(sample_rate * duration); i++) {
        buffer[i] = 0.5 * sin(2 * M_PI * frequency * (i / (double)sample_rate));
    }
}

void apply_gain(double *buffer, int length, double gain) {
    for (int i = 0; i < length; i++) {
        buffer[i] *= gain;
    }
}

void write_to_file(const char *filename, double *buffer, int length, int sample_rate) {
    SF_INFO sfinfo;
    sfinfo.frames = length;
    sfinfo.samplerate = sample_rate;
    sfinfo.channels = 1; // Mono
    sfinfo.format = SF_FORMAT_WAV | SF_FORMAT_PCM_16;

    SNDFILE *outfile = sf_open(filename, SFM_WRITE, &sfinfo);
    if (outfile == NULL) {
        fprintf(stderr, "Could not open file for writing: %s\n", sf_strerror(NULL));
        exit(1);
    }

    sf_writef_double(outfile, buffer, length);
    sf_close(outfile);
}

int main() {
    int sample_count = (int)(SAMPLE_RATE * DURATION);
    double *buffer = (double *)malloc(sample_count * sizeof(double));
    if (buffer == NULL) {
        fprintf(stderr, "Failed to allocate memory for audio buffer\n");
        return 1;
    }

    // Generate sine wave
    generate_sine_wave(FREQUENCY, DURATION, buffer, SAMPLE_RATE);

    // Apply gain
    apply_gain(buffer, sample_count, 0.8);

    // Write to output file
    const char *filename = "sine_wave.wav";
    write_to_file(filename, buffer, sample_count, SAMPLE_RATE);
    
    printf("Sine wave audio generated and saved as '%s'\n", filename);

    free(buffer);
    return 0;
}