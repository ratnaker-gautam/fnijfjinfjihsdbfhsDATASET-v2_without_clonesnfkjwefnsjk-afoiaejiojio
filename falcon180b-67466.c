//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024   // number of samples
#define fs 44100 // sampling frequency in Hz
#define fc 1000  // cutoff frequency in Hz

void low_pass_filter(double *signal, double *filtered_signal) {
    double cutoff_freq_ratio = (double)fc / fs;
    double gain = 1.0 / (1.0 + cutoff_freq_ratio + 0.1);
    double b0 = gain;
    double b1 = -2 * cutoff_freq_ratio * gain;
    double a0 = 1 - b1;
    double a1 = -b0 - b1;

    for(int i=0; i<N; i++) {
        double xn = signal[i];
        double yn = b0 * xn + b1 * filtered_signal[i-1] - a1 * filtered_signal[i-2];
        filtered_signal[i] = yn;
    }
}

int main() {
    double signal[N];
    double filtered_signal[N];

    // generate a sine wave with frequency 1000 Hz
    for(int i=0; i<N; i++) {
        double t = (double)i / fs;
        signal[i] = sin(2.0 * M_PI * 1000 * t);
    }

    // apply low-pass filter with cutoff frequency 1000 Hz
    low_pass_filter(signal, filtered_signal);

    // save filtered signal to a file
    FILE *fp;
    fp = fopen("filtered_signal.txt", "w");
    if(fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }
    for(int i=0; i<N; i++) {
        fprintf(fp, "%f\n", filtered_signal[i]);
    }
    fclose(fp);

    return 0;
}