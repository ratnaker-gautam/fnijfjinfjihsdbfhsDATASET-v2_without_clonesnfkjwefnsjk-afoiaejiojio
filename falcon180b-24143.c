//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000 // number of samples
#define FS 44100 // sampling frequency

// generate a sine wave signal
void generate_signal(double *signal) {
    for (int i = 0; i < N; i++) {
        signal[i] = sin(2 * M_PI * 440 * i / FS);
    }
}

// apply a low-pass filter to the signal
void low_pass_filter(double *signal, double *filtered_signal) {
    const double cutoff_frequency = 2000;
    const double gain = 1;
    const double alpha = 2 * cutoff_frequency * M_PI / FS;
    const double beta = -2 * alpha;
    const double a0 = 1 + alpha - beta;
    const double a1 = -2 * alpha + beta;
    const double a2 = alpha - beta;
    const double b0 = gain;
    const double b1 = 0;
    const double b2 = 0;

    double xn1 = 0;
    double xn2 = 0;
    double yn1 = 0;
    double yn2 = 0;

    for (int i = 0; i < N; i++) {
        double xn = signal[i];
        double yn = (b0 * xn + b1 * xn1 + b2 * xn2 - a1 * yn1 - a2 * yn2) / a0;
        filtered_signal[i] = yn;
        xn2 = xn1;
        xn1 = xn;
        yn2 = yn1;
        yn1 = yn;
    }
}

int main() {
    double signal[N];
    double filtered_signal[N];

    generate_signal(signal);
    low_pass_filter(signal, filtered_signal);

    // save the original and filtered signals to files
    FILE *fp_signal = fopen("signal.txt", "w");
    FILE *fp_filtered_signal = fopen("filtered_signal.txt", "w");

    if (fp_signal == NULL || fp_filtered_signal == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    for (int i = 0; i < N; i++) {
        fprintf(fp_signal, "%f\n", signal[i]);
        fprintf(fp_filtered_signal, "%f\n", filtered_signal[i]);
    }

    fclose(fp_signal);
    fclose(fp_filtered_signal);

    return 0;
}