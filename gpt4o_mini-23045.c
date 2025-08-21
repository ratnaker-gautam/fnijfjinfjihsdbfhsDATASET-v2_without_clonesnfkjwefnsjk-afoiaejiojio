//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define FILTER_TAPS 5
#define MAX_SAMPLES 1024

void apply_fir_filter(const float *input, float *output, const float *filter, int input_size) {
    for (int n = 0; n < input_size; n++) {
        output[n] = 0.0;
        for (int k = 0; k < FILTER_TAPS; k++) {
            if (n - k >= 0) {
                output[n] += filter[k] * input[n - k];
            }
        }
    }
}

void read_signal(const char *filename, float *signal, int *size) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open input file");
        exit(EXIT_FAILURE);
    }
    *size = fread(signal, sizeof(float), MAX_SAMPLES, file);
    fclose(file);
}

void write_signal(const char *filename, const float *signal, int size) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Could not open output file");
        exit(EXIT_FAILURE);
    }
    fwrite(signal, sizeof(float), size, file);
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input file> <output file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    float signal[MAX_SAMPLES];
    float filtered_signal[MAX_SAMPLES];
    float filter[FILTER_TAPS] = { 0.2, 0.2, 0.2, 0.2, 0.2 };
    int signal_size;

    read_signal(argv[1], signal, &signal_size);
    apply_fir_filter(signal, filtered_signal, filter, signal_size);
    write_signal(argv[2], filtered_signal, signal_size);

    printf("FIR filter applied successfully.\n");
    return EXIT_SUCCESS;
}