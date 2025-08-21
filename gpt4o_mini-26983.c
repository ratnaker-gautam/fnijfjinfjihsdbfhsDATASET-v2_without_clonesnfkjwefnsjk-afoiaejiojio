//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <sndfile.h>
#include <math.h>

#define MAX_SAMPLES 44100 // Maximum samples read in 1 second
#define ECHO_DELAY 0.2    // Echo delay in seconds
#define ECHO_DECAY 0.5    // Echo feedback

void apply_echo(float *buffer, sf_count_t frames, int channels) {
    int delay_samples = (int)(ECHO_DELAY * 44100); // Convert delay to samples
    for (sf_count_t i = delay_samples; i < frames; i++) {
        for (int c = 0; c < channels; c++) {
            buffer[i * channels + c] += buffer[(i - delay_samples) * channels + c] * ECHO_DECAY;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file.wav> <output_file.wav>\n", argv[0]);
        return 1;
    }

    SF_INFO sfinfo = {0};
    SNDFILE *infile = sf_open(argv[1], SFM_READ, &sfinfo);
    if (infile == NULL) {
        fprintf(stderr, "Error opening input file: %s\n", sf_strerror(NULL));
        return 1;
    }

    SNDFILE *outfile = sf_open(argv[2], SFM_WRITE, &sfinfo);
    if (outfile == NULL) {
        fprintf(stderr, "Error opening output file: %s\n", sf_strerror(NULL));
        sf_close(infile);
        return 1;
    }

    float *buffer = (float *)malloc(MAX_SAMPLES * sfinfo.channels * sizeof(float));
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        sf_close(infile);
        sf_close(outfile);
        return 1;
    }

    sf_count_t read_frames;
    while ((read_frames = sf_readf_float(infile, buffer, MAX_SAMPLES)) > 0) {
        apply_echo(buffer, read_frames, sfinfo.channels);
        sf_writef_float(outfile, buffer, read_frames);
    }

    free(buffer);
    sf_close(infile);
    sf_close(outfile);

    printf("Echo applied successfully and saved to %s\n", argv[2]);
    return 0;
}