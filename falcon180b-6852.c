//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: cheerful
/* A cheerful C program for digital signal processing */

#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>

#define N 512 /* number of samples */
#define PI 3.14159265358979323846 /* value of pi */
#define FREQ 440 /* frequency of the signal */

/* function to generate a sine wave signal */
void generate_signal(double* signal) {
    int i;
    double t;

    for (i = 0; i < N; i++) {
        t = (double)i / (double)N * 2 * PI * FREQ;
        signal[i] = sin(t);
    }
}

/* function to perform FFT on the signal */
void fft(double* signal, complex* fft_signal) {
    int n, k, m;
    complex w;

    for (k = 0; k < N; k++) {
        fft_signal[k] = 0;
    }

    for (n = 1; n <= N; n *= 2) {
        w = cexp(I * 2 * PI / n);
        for (k = 0; k < N; k += n) {
            for (m = 0; m < n / 2; m++) {
                fft_signal[k + m] += fft_signal[k + m + n / 2] * w;
                fft_signal[k + m + n / 2] *= w;
            }
        }
    }
}

/* main function */
int main() {
    double signal[N];
    complex fft_signal[N];
    FILE *fp;

    /* generate the signal */
    generate_signal(signal);

    /* perform FFT on the signal */
    fft(signal, fft_signal);

    /* save the signal and its FFT to a file */
    fp = fopen("signal.txt", "w");
    for (int i = 0; i < N; i++) {
        fprintf(fp, "%f %f\n", signal[i], creal(fft_signal[i]));
    }
    fclose(fp);

    return 0;
}