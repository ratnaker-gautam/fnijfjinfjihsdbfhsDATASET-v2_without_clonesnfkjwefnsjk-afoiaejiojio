//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define NUM_SAMPLES 44100
#define WINDOW_SIZE 1024
#define OVERLAP 512

double window[WINDOW_SIZE];
double overlap[OVERLAP];

void generate_window(void) {
    double sum = 0.0;
    for (int i = 0; i < WINDOW_SIZE; i++) {
        double x = (double)i / (WINDOW_SIZE - 1);
        window[i] = 0.5 * (1.0 - cos(2.0 * M_PI * x));
        sum += window[i];
    }
    for (int i = 0; i < WINDOW_SIZE; i++) {
        window[i] /= sum;
    }
}

void apply_window(double *data, int length) {
    for (int i = 0; i < length; i++) {
        data[i] *= window[i];
    }
}

void fft(double *data, int length) {
    int n = length;
    int m = 0;
    while (n > 1) {
        m = n % 2;
        if (m == 0) {
            m = 2;
        }
        for (int i = 0; i < n / 2; i++) {
            double temp = data[i];
            data[i] = data[i + m];
            data[i + m] = temp;
        }
        n /= 2;
    }
}

void ifft(double *data, int length) {
    int n = length;
    int m = 1;
    while (n > 1) {
        m = n / 2;
        for (int i = 0; i < n / 2; i++) {
            double temp = data[i];
            data[i] = data[i + m];
            data[i + m] = temp;
        }
        n /= 2;
    }
}

void power_spectrum(double *data, int length) {
    fft(data, length);
    for (int i = 0; i < length / 2; i++) {
        data[i] = sqrt(data[i] * data[i] + data[length - 1 - i] * data[length - 1 - i]);
    }
}

int main() {
    srand(time(NULL));
    double data[NUM_SAMPLES];
    for (int i = 0; i < NUM_SAMPLES; i++) {
        data[i] = rand() / RAND_MAX;
    }
    generate_window();
    for (int i = 0; i < NUM_SAMPLES; i++) {
        apply_window(&data[i], 1);
    }
    fft(data, NUM_SAMPLES);
    power_spectrum(data, NUM_SAMPLES / 2);
    for (int i = 0; i < NUM_SAMPLES / 2; i++) {
        printf("%f\n", data[i]);
    }
    ifft(data, NUM_SAMPLES);
    for (int i = 0; i < NUM_SAMPLES; i++) {
        printf("%f\n", data[i]);
    }
    return 0;
}