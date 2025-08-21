//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define PI 3.14159265358979323846

void generate_sine_wave(double *wave, int length) {
    int i;
    for (i = 0; i < length; i++) {
        wave[i] = sin(2 * PI * (double) i / (double) length);
    }
}

void apply_lowpass_filter(double *wave, double *filtered_wave, int length, double cutoff_frequency) {
    int i;
    double alpha = 2 * cutoff_frequency * PI / (double) length;
    for (i = 0; i < length; i++) {
        double sum = 0;
        int j;
        for (j = 0; j < length; j++) {
            sum += wave[(i - j + length) % length] * cos(alpha * (double) j);
        }
        filtered_wave[i] = sum;
    }
}

int main() {
    double wave[N], filtered_wave[N];
    generate_sine_wave(wave, N);

    double cutoff_frequency = 0.2;
    int length = N;
    apply_lowpass_filter(wave, filtered_wave, length, cutoff_frequency);

    FILE *output_file = fopen("filtered_wave.txt", "w");
    if (output_file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    int i;
    for (i = 0; i < length; i++) {
        fprintf(output_file, "%f\n", filtered_wave[i]);
    }

    fclose(output_file);

    return 0;
}