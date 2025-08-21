//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024 //number of samples
#define FS 44100 //sampling frequency
#define PI 3.14159265358979323846

//function to generate a sine wave
void generateSine(double *sine, int n) {
    for (int i = 0; i < n; i++) {
        sine[i] = sin(2*PI*i/n);
    }
}

//function to apply a low pass filter
void lowPassFilter(double *input, double *output, int n) {
    for (int i = 0; i < n; i++) {
        output[i] = input[i] * 0.7;
    }
}

//function to apply a high pass filter
void highPassFilter(double *input, double *output, int n) {
    for (int i = 0; i < n; i++) {
        output[i] = input[i] * 0.3;
    }
}

//function to apply a band pass filter
void bandPassFilter(double *input, double *output, int n, double fc) {
    for (int i = 0; i < n; i++) {
        double omega = 2*PI*fc/FS;
        double b0 = sin(omega);
        double b1 = 2*cos(omega);
        double a0 = 1 + b1*b0/2;
        double a1 = -b0*b1/2;
        double y = (b0*input[i] + b1*input[i-1] + a1*output[i-1] + a0*output[i-2])/(a0+a1);
        output[i] = y;
    }
}

//function to apply a notch filter
void notchFilter(double *input, double *output, int n, double fc) {
    for (int i = 0; i < n; i++) {
        double omega = 2*PI*fc/FS;
        double b0 = 1;
        double b1 = -2*cos(omega);
        double a0 = 1 + b1*b0/2;
        double a1 = -b0*b1/2;
        double y = (b0*input[i] + b1*input[i-1] + a1*output[i-1] + a0*output[i-2])/(a0+a1);
        output[i] = y;
    }
}

//main function
int main() {
    double sine[N];
    double lowPass[N];
    double highPass[N];
    double bandPass[N];
    double notch[N];
    generateSine(sine, N);
    lowPassFilter(sine, lowPass, N);
    highPassFilter(sine, highPass, N);
    bandPassFilter(sine, bandPass, N, 1000);
    notchFilter(sine, notch, N, 2000);
    return 0;
}