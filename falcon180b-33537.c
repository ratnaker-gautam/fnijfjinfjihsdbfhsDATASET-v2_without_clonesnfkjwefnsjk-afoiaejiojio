//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define Fs 44100
#define PI 3.14159265358979323846

double x[N], y[N];
double freq = 440;
double amp = 1.0;
double phase = 0.0;

void generate_sine_wave(double freq, double amp, double phase) {
    for(int i=0; i<N; i++) {
        x[i] = amp*sin(2*PI*freq*i/Fs + phase);
    }
}

void apply_filter(double* input, double* output, int filter_size, double* filter_coeffs) {
    for(int i=0; i<N; i++) {
        double sum = 0.0;
        for(int j=0; j<filter_size; j++) {
            sum += input[i-j] * filter_coeffs[j];
        }
        output[i] = sum;
    }
}

int main() {
    generate_sine_wave(freq, amp, phase);
    double filter_coeffs[5] = {1.0, 2.0, 3.0, 2.0, 1.0};
    double input[N];
    double output[N];
    for(int i=0; i<N; i++) {
        input[i] = x[i];
    }
    apply_filter(input, output, 5, filter_coeffs);
    for(int i=0; i<N; i++) {
        y[i] = output[i];
    }
    FILE* fp = fopen("output.raw", "wb");
    if(fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }
    for(int i=0; i<N; i++) {
        fwrite(&y[i], sizeof(double), 1, fp);
    }
    fclose(fp);
    return 0;
}