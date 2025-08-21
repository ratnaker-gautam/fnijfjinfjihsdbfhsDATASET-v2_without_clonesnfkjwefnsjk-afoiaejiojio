//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define PI 3.14159265358979323846

int main() {

    // Define signal parameters
    int N = 1024; // Signal length
    double fs = 44100; // Sampling frequency
    double fc = 1000; // Center frequency
    double A = 1; // Amplitude

    // Create time vector
    double t[N];
    for(int n=0; n<N; n++) {
        t[n] = (double)n/fs;
    }

    // Create complex signal
    double Re[N], Im[N];
    for(int n=0; n<N; n++) {
        Re[n] = A*cos(2*PI*fc*t[n]);
        Im[n] = 0;
    }
    double s[N];
    for(int n=0; n<N; n++) {
        s[n] = Re[n] + 1i*Im[n];
    }

    // Plot signal
    FILE *fp;
    fp = fopen("signal.txt", "w");
    for(int n=0; n<N; n++) {
        fprintf(fp, "%f %f\n", t[n], creal(s[n]));
    }
    fclose(fp);

    // Perform Fourier transform
    double S[N];
    for(int n=0; n<N; n++) {
        S[n] = 0;
        for(int m=0; m<N; m++) {
            S[n] += s[m]*exp(-1i*2*PI*m*n/N);
        }
    }

    // Plot frequency spectrum
    fp = fopen("spectrum.txt", "w");
    for(int n=0; n<N/2; n++) {
        fprintf(fp, "%f %f\n", n*fs/N, cabs(S[n]));
    }
    fclose(fp);

    return 0;
}