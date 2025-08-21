//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sndfile.h>

#define BUFFER_SIZE 1024

void print_statistics(double *data, int count) {
    double sum = 0.0, mean, variance = 0.0, stddev;

    for (int i = 0; i < count; i++) {
        sum += data[i];
    }

    mean = sum / count;

    for (int i = 0; i < count; i++) {
        variance += pow(data[i] - mean, 2);
    }
    
    variance /= count;
    stddev = sqrt(variance);

    printf("Mean: %.4f\n", mean);
    printf("Variance: %.4f\n", variance);
    printf("Standard Deviation: %.4f\n", stddev);
}

void process_audio(const char *filename) {
    SNDFILE *infile, *outfile;
    SF_INFO sfinfo;
    double buffer[BUFFER_SIZE];
    double audio_data[BUFFER_SIZE];
    int read_count;
    int total_samples = 0;

    // Open input file
    infile = sf_open(filename, SFM_READ, &sfinfo);
    if (!infile) {
        fprintf(stderr, "Could not open input file: %s\n", sf_strerror(NULL));
        return;
    }

    // Creating output file with the same parameters
    outfile = sf_open("output.wav", SFM_WRITE, &sfinfo);
    if (!outfile) {
        fprintf(stderr, "Could not open output file: %s\n", sf_strerror(NULL));
        sf_close(infile);
        return;
    }

    while ((read_count = sf_readf_double(infile, buffer, BUFFER_SIZE)) > 0) {
        // Copy data to audio_data for statistics
        for (int i = 0; i < read_count; i++) {
            audio_data[total_samples++] = buffer[i];
        }

        // Process audio data (for example, normalize)
        for (int i = 0; i < read_count; i++) {
            buffer[i] *= 0.5;  // simple normalization
        }

        // Write processed data to output file
        sf_writef_double(outfile, buffer, read_count);
    }

    // Print statistics
    print_statistics(audio_data, total_samples);

    // Clean up
    sf_close(infile);
    sf_close(outfile);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_audio_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    process_audio(argv[1]);
    return EXIT_SUCCESS;
}