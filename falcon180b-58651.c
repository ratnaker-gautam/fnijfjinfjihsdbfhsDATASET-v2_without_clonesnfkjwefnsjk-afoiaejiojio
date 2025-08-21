//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000
#define PI 3.14159
#define FS 1000

void generate_signal(double *signal);
void apply_filter(double *signal, double *filtered_signal);
void plot_signal(double *signal);

int main() {
    double signal[N];
    double filtered_signal[N];

    generate_signal(signal);
    apply_filter(signal, filtered_signal);
    plot_signal(filtered_signal);

    return 0;
}

void generate_signal(double *signal) {
    int i;
    for (i = 0; i < N; i++) {
        signal[i] = sin(2 * PI * i / FS);
    }
}

void apply_filter(double *signal, double *filtered_signal) {
    int i;
    double filter_coefficients[5] = {0.1, 0.2, 0.3, 0.2, 0.1};
    double sum = 0;

    for (i = 0; i < N; i++) {
        sum = 0;
        for (int j = 0; j < 5; j++) {
            sum += signal[i - j] * filter_coefficients[j];
        }
        filtered_signal[i] = sum;
    }
}

void plot_signal(double *signal) {
    int i;
    for (i = 0; i < N; i++) {
        printf("%f ", signal[i]);
    }
    printf("\n");
}