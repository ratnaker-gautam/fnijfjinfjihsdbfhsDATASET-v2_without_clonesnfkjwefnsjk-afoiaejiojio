//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <sndfile.h>

#define SAMPLE_RATE 44100
#define FILTER_ORDER 5

typedef struct {
    double a[FILTER_ORDER + 1];
    double b[FILTER_ORDER + 1];
    double x[FILTER_ORDER + 1];
    double y[FILTER_ORDER + 1];
} LowPassFilter;

void initialize_filter(LowPassFilter *filter, double cutoff) {
    // A simple low-pass filter design based on the cutoff frequency
    for (int i = 0; i <= FILTER_ORDER; i++) {
        filter->b[i] = (i == 0) ? cutoff : 0;
        filter->a[i] = (i == 0) ? 1 : 0;
    }
    for (int i = 0; i < FILTER_ORDER; i++) {
        filter->x[i] = 0;
        filter->y[i] = 0;
    }
}

double process_filter(LowPassFilter *filter, double input) {
    // Simple direct-form realization of the filter
    for (int i = FILTER_ORDER; i > 0; i--) {
        filter->x[i] = filter->x[i - 1];
        filter->y[i] = filter->y[i - 1];
    }
    filter->x[0] = input;

    filter->y[0] = filter->b[0] * filter->x[0];
    for (int i = 1; i <= FILTER_ORDER; i++) {
        filter->y[0] += filter->b[i] * filter->x[i] - filter->a[i] * filter->y[i];
    }

    return filter->y[0];
}

void process_audio(const char *input_file, const char *output_file, double cutoff) {
    SNDFILE *infile, *outfile;
    SF_INFO sfinfo;

    infile = sf_open(input_file, SFM_READ, &sfinfo);
    if (!infile) {
        fprintf(stderr, "Failed to open input file '%s': %s\n", input_file, sf_strerror(NULL));
        return;
    }

    outfile = sf_open(output_file, SFM_WRITE, &sfinfo);
    if (!outfile) {
        fprintf(stderr, "Failed to open output file '%s': %s\n", output_file, sf_strerror(NULL));
        sf_close(infile);
        return;
    }

    LowPassFilter filter;
    initialize_filter(&filter, cutoff);

    double buffer[1024];
    sf_count_t readcount;
    while ((readcount = sf_readf_double(infile, buffer, 1024)) > 0) {
        for (int i = 0; i < readcount; i++) {
            buffer[i] = process_filter(&filter, buffer[i]);
        }
        sf_writef_double(outfile, buffer, readcount);
    }

    sf_close(infile);
    sf_close(outfile);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input.wav> <output.wav> <cutoff frequency>\n", argv[0]);
        return 1;
    }

    const char *input_file = argv[1];
    const char *output_file = argv[2];
    double cutoff = atof(argv[3]);

    printf("Processing audio from '%s' to '%s' with cutoff frequency of %.2f Hz...\n",
           input_file, output_file, cutoff);

    process_audio(input_file, output_file, cutoff);
    printf("Processing complete.\n");

    return 0;
}