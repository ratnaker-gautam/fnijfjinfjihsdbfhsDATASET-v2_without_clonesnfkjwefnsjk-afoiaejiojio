//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <sndfile.h>

#define MAX_BUFFER_SIZE 1024

void process_audio(float *buffer, sf_count_t frames) {
    // Simple audio effect: apply a gain and a simple filter
    float gain = 0.5f; // Gain factor
    float prev_sample = 0.0f; // For simple low-pass filter

    for (sf_count_t i = 0; i < frames; i++) {
        // Apply gain
        buffer[i] *= gain;

        // Apply simple low-pass filter
        buffer[i] = (buffer[i] + prev_sample) / 2;
        prev_sample = buffer[i];
    }
}

void check_sndfile_error(int err) {
    if (err) {
        fprintf(stderr, "Error: %s\n", sf_strerror(NULL));
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.wav> <output.wav>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Input file
    SNDFILE *infile;
    SF_INFO sfinfo;
    
    // Clear sfinfo structure
    memset(&sfinfo, 0, sizeof(sfinfo));

    // Open the input file
    infile = sf_open(argv[1], SFM_READ, &sfinfo);
    if (!infile) {
        fprintf(stderr, "Could not open input file: %s\n", argv[1]);
        check_sndfile_error(sf_error(NULL));
    }

    // Print audio file info
    printf("Input File Info:\n");
    printf("  Format: %d\n", sfinfo.format);
    printf("  Channels: %d\n", sfinfo.channels);
    printf("  Sample Rate: %d\n", sfinfo.samplerate);
    printf("  Frames: %lld\n", sfinfo.frames);

    // Output file
    SNDFILE *outfile;
    
    // Reopen the output file
    outfile = sf_open(argv[2], SFM_WRITE, &sfinfo);
    if (!outfile) {
        fprintf(stderr, "Could not open output file: %s\n", argv[2]);
        check_sndfile_error(sf_error(NULL));
    }

    // Allocating buffer
    float buffer[MAX_BUFFER_SIZE];
    sf_count_t read_count;

    // Processing the audio
    while ((read_count = sf_readf_float(infile, buffer, MAX_BUFFER_SIZE)) > 0) {
        process_audio(buffer, read_count);
        sf_writef_float(outfile, buffer, read_count);
    }

    // Closing files
    sf_close(infile);
    sf_close(outfile);

    printf("Processing complete! Output written to %s\n", argv[2]);
    return EXIT_SUCCESS;
}