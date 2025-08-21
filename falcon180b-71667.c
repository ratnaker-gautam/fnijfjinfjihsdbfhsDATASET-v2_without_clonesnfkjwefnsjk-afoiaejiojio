//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SAMPLES 10000
#define WINDOW_SIZE 512

double samples[MAX_SAMPLES];
double window[WINDOW_SIZE];
double sum = 0.0;
double mean = 0.0;
double variance = 0.0;
double std_dev = 0.0;

void hamming_window(double *window, int size) {
    int i;
    for (i = 0; i < size; i++) {
        window[i] = 0.54 - 0.46 * cos(2 * M_PI * i / (size - 1));
    }
}

void calculate_stats(double *samples, int size) {
    int i;
    double sum_squared = 0.0;

    for (i = 0; i < size; i++) {
        sum += samples[i];
    }

    mean = sum / size;

    for (i = 0; i < size; i++) {
        sum_squared += pow(samples[i] - mean, 2);
    }

    variance = sum_squared / size;
    std_dev = sqrt(variance);
}

int main() {
    int i, j;
    FILE *input_file;
    input_file = fopen("input.raw", "rb");

    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    for (i = 0; i < MAX_SAMPLES &&!feof(input_file); i++) {
        fread(&samples[i], sizeof(double), 1, input_file);
    }

    fclose(input_file);

    hamming_window(window, WINDOW_SIZE);

    for (i = 0; i < MAX_SAMPLES; i++) {
        for (j = 0; j < WINDOW_SIZE && i + j < MAX_SAMPLES; j++) {
            samples[i + j] *= window[j];
        }
    }

    calculate_stats(samples, MAX_SAMPLES);

    printf("Mean: %lf\n", mean);
    printf("Variance: %lf\n", variance);
    printf("Standard Deviation: %lf\n", std_dev);

    return 0;
}