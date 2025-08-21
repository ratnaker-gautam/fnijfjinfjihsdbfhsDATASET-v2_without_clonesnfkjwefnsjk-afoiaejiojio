//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <sndfile.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 1024
#define VOLUME 0.5

void apply_gain(float *buffer, sf_count_t frames, float gain) {
    for (sf_count_t i = 0; i < frames; i++) {
        buffer[i] *= gain;
        if (buffer[i] > 1.0) buffer[i] = 1.0;
        if (buffer[i] < -1.0) buffer[i] = -1.0;
    }
}

void apply_reverb(float *input, float *output, sf_count_t frames, float decay) {
    int delay_samples = (int)(0.15 * SAMPLE_RATE); // 150ms delay
    for (sf_count_t i = 0; i < frames; i++) {
        output[i] = input[i];
        if (i >= delay_samples) {
            output[i] += decay * input[i - delay_samples];
        }
    }
}

void generate_sine_wave(float *buffer, sf_count_t frames, float frequency, float amplitude) {
    for (sf_count_t i = 0; i < frames; i++) {
        buffer[i] = amplitude * sinf(2 * M_PI * frequency * i / SAMPLE_RATE);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input.wav> <output.wav>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *input_file = argv[1];
    const char *output_file = argv[2];

    SF_INFO sfinfo;
    SNDFILE *infile = sf_open(input_file, SFM_READ, &sfinfo);
    if (!infile) {
        fprintf(stderr, "Unable to open input file %s\n", input_file);
        return EXIT_FAILURE;
    }

    if (sfinfo.channels != 1) {
        fprintf(stderr, "Input file must be mono.\n");
        sf_close(infile);
        return EXIT_FAILURE;
    }

    float *input_buffer = malloc(FRAMES_PER_BUFFER * sizeof(float));
    if (!input_buffer) {
        fprintf(stderr, "Memory allocation error.\n");
        sf_close(infile);
        return EXIT_FAILURE;
    }

    SNDFILE *outfile = sf_open(output_file, SFM_WRITE, &sfinfo);
    if (!outfile) {
        fprintf(stderr, "Unable to open output file %s\n", output_file);
        free(input_buffer);
        sf_close(infile);
        return EXIT_FAILURE;
    }

    sf_count_t readcount;
    while ((readcount = sf_readf_float(infile, input_buffer, FRAMES_PER_BUFFER)) > 0) {
        apply_gain(input_buffer, readcount, VOLUME);

        float *output_buffer = malloc(readcount * sizeof(float));
        if (!output_buffer) {
            fprintf(stderr, "Memory allocation error.\n");
            free(input_buffer);
            sf_close(infile);
            sf_close(outfile);
            return EXIT_FAILURE;
        }

        apply_reverb(input_buffer, output_buffer, readcount, 0.5f);

        sf_writef_float(outfile, output_buffer, readcount);
        free(output_buffer);
    }

    free(input_buffer);
    sf_close(infile);
    sf_close(outfile);

    printf("Audio processing finished. Output saved to %s\n", output_file);
    return EXIT_SUCCESS;
}