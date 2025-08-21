//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000 // number of samples
#define fs 44100 // sampling frequency

// function prototypes
void generate_signal(double signal[], int n);
void apply_filter(double signal[], double filter_coeffs[], int n);
void print_array(double array[], int n);

int main() {
    double signal[N];
    double filter_coeffs[5] = {1, -1, 1, -1, 1}; // low-pass filter
    double filtered_signal[N];

    // generate signal
    generate_signal(signal, N);

    // apply filter
    apply_filter(signal, filter_coeffs, N);

    // print original and filtered signals
    printf("Original signal:\n");
    print_array(signal, N);
    printf("\nFiltered signal:\n");
    print_array(filtered_signal, N);

    return 0;
}

void generate_signal(double signal[], int n) {
    for (int i = 0; i < n; i++) {
        signal[i] = sin(2 * M_PI * i / (fs / 2)); // sine wave with frequency of 1/2 sampling rate
    }
}

void apply_filter(double signal[], double filter_coeffs[], int n) {
    double filtered_signal[n];
    filtered_signal[0] = signal[0] * filter_coeffs[0] + signal[1] * filter_coeffs[1] + signal[2] * filter_coeffs[2];
    for (int i = 3; i < n; i++) {
        filtered_signal[i] = signal[i - 1] * filter_coeffs[0] + signal[i - 2] * filter_coeffs[1] + signal[i - 3] * filter_coeffs[2] - signal[i - 4] * filter_coeffs[3] - signal[i - 5] * filter_coeffs[4];
    }
    for (int i = 0; i < n; i++) {
        signal[i] = filtered_signal[i];
    }
}

void print_array(double array[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%lf ", array[i]);
    }
    printf("\n");
}