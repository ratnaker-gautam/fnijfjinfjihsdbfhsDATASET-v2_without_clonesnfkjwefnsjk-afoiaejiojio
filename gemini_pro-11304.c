//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: brave
// A Bold Digital Signal Processing Symphony

#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>
#include <fftw3.h>

// An Overture of Constants
#define N 1024  // The Length of Our Orchestral Opus
#define PI 3.141592653589793

// The Heart of Our Signal Symphony
void dsp_masterpiece(fftw_complex *x, fftw_complex *X) {
    // FFT: The Maestro's Wand to Unveil Hidden Harmonies
    fftw_plan plan = fftw_plan_dft_1d(N, x, X, FFTW_FORWARD, FFTW_ESTIMATE);
    fftw_execute(plan);

    // The Decibel's Diva Act: Amplifying Our Signals with Elegance
    for (int i = 0; i < N; i++) {
        X[i] /= N;  // Normalizing to Preserve Grace
        X[i] = 20 * log10(sqrt(creal(X[i] * X[i]) + cimag(X[i] * X[i])));
    }

    // The Maestro's Final Bow: Freeing the Ensemble
    fftw_destroy_plan(plan);
}

int main() {
    // The Overture: Creating Our Orchestral Space
    fftw_complex *x = malloc(N * sizeof(fftw_complex));
    fftw_complex *X = malloc(N * sizeof(fftw_complex));

    // The Crescendo: Filling Our Orchestra with Notes
    for (int i = 0; i < N; i++) {
        double t = i / (double) N;
        x[i] = 0.5 * (1 + sin(2 * PI * 100 * t) + 0.25 * sin(2 * PI * 250 * t));
    }

    // The Grand Symphony: Unfolding the Hidden Melodies
    dsp_masterpiece(x, X);

    // The Encore: Sharing Our Musical Masterpiece
    for (int i = 0; i < N; i++) {
        printf("%.2f ", X[i]);
    }
    printf("\n");

    // The Finale: Disbanding Our Ensemble
    free(x);
    free(X);

    return 0;
}