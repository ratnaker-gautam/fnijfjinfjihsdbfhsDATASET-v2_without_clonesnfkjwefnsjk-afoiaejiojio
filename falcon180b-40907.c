//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // signal length
#define Fs 44100 // sampling frequency
#define Fc 2000 // cutoff frequency for low-pass filter

float x[N], y[N]; // signal arrays
float h[N]; // filter coefficients

void create_signal() {
    for (int i = 0; i < N; i++) {
        x[i] = sin(2 * M_PI * 1000 * i / Fs); // 1kHz sine wave
    }
}

void create_filter(float cutoff_freq) {
    float wc = 2 * M_PI * cutoff_freq / Fs;
    for (int i = 0; i < N; i++) {
        h[i] = 0.5 * (1 - cos(wc * i)); // low-pass filter coefficients
    }
}

void convolution() {
    for (int i = 0; i < N; i++) {
        y[i] = 0;
        for (int j = 0; j < N; j++) {
            y[i] += x[j] * h[i - j]; // convolution
        }
    }
}

void write_to_file(char* filename) {
    FILE *fp;
    fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }
    for (int i = 0; i < N; i++) {
        fwrite(&y[i], sizeof(float), 1, fp);
    }
    fclose(fp);
}

int main() {
    create_signal();
    create_filter(Fc);
    convolution();
    write_to_file("output.raw");
    return 0;
}