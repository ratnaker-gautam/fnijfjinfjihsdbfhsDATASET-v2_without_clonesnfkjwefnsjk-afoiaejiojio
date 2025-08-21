//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sndfile.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define AMPLITUDE 0.5

void apply_reverb(float *buffer, long frames, float decay_factor) {
    for (long i = 1; i < frames; i++) {
        buffer[i] += buffer[i - 1] * decay_factor;
    }
}

void apply_low_pass_filter(float *buffer, long frames, float cutoff_freq) {
    float RC = 1.0 / (2.0 * M_PI * cutoff_freq);
    float dt = 1.0 / SAMPLE_RATE;
    float alpha = dt / (RC + dt);
    for (long i = 1; i < frames; i++) {
        buffer[i] = buffer[i - 1] + (alpha * (buffer[i] - buffer[i - 1]));
    }
}

void generate_sine_wave(float *buffer, long frames, float frequency) {
    for (long i = 0; i < frames; i++) {
        buffer[i] = AMPLITUDE * sinf(2.0 * M_PI * frequency * ((float)i / SAMPLE_RATE));
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <output_file.wav> <frequency>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *output_file = argv[1];
    float frequency = atof(argv[2]);
    long frames = SAMPLE_RATE * 5; // 5 seconds of audio

    float *buffer = malloc(frames * sizeof(float));
    if (buffer == NULL) {
        fprintf(stderr, "Failed to allocate memory for audio samples.\n");
        return EXIT_FAILURE;
    }

    // Generate a sine wave
    generate_sine_wave(buffer, frames, frequency);

    // Apply effects
    apply_reverb(buffer, frames, 0.5f); // 50% decay
    apply_low_pass_filter(buffer, frames, 5000); // 5 kHz cutoff

    // Prepare to write audio file
    SF_INFO sfinfo;
    memset(&sfinfo, 0, sizeof(sfinfo));
    sfinfo.frames = frames;
    sfinfo.samplerate = SAMPLE_RATE;
    sfinfo.channels = 1; // Mono
    sfinfo.format = SF_FORMAT_WAV | SF_FORMAT_PCM_16;

    SNDFILE *outfile = sf_open(output_file, SFM_WRITE, &sfinfo);
    if (!outfile) {
        fprintf(stderr, "Failed to open output file: %s\n", sf_strerror(NULL));
        free(buffer);
        return EXIT_FAILURE;
    }

    // Write samples to file
    sf_writef_float(outfile, buffer, frames);
    sf_close(outfile);
    
    free(buffer);
    printf("Successfully generated %s with frequency %.2f Hz\n", output_file, frequency);
    return EXIT_SUCCESS;
}