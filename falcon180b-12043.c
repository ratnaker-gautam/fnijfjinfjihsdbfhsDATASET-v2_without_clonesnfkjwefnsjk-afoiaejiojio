//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <fftw3.h>

#define PI 3.14159265358979323846

// Function to generate a sine wave
void generate_sine_wave(double *signal, int n, double freq, double amp)
{
    double t = 0;
    for (int i = 0; i < n; i++)
    {
        signal[i] = amp * sin(2 * PI * freq * t);
        t += 1.0 / freq;
    }
}

// Function to perform FFT on a signal
void perform_fft(double *signal, int n, fftw_complex *fft_signal)
{
    fftw_plan plan = fftw_plan_dft_1d(n, signal, fft_signal, FFTW_FORWARD, FFTW_MEASURE);
    fftw_execute(plan);
    fftw_destroy_plan(plan);
}

// Function to print the frequency spectrum
void print_spectrum(fftw_complex *fft_signal, int n)
{
    double freq_res = 1.0 / (double)n;
    for (int i = 0; i < n / 2; i++)
    {
        printf("%d %.2f %d\n", i, freq_res * i, cabs(fft_signal[i]));
    }
}

int main()
{
    int n = 1024;
    double freq = 440.0;
    double amp = 1.0;
    double *signal = (double *)malloc(n * sizeof(double));
    fftw_complex *fft_signal = (fftw_complex *)fftw_malloc(sizeof(fftw_complex) * n);
    fftw_plan plan = fftw_plan_dft_1d(n, signal, fft_signal, FFTW_FORWARD, FFTW_MEASURE);

    // Generate sine wave
    generate_sine_wave(signal, n, freq, amp);

    // Perform FFT
    fftw_execute(plan);

    // Print frequency spectrum
    print_spectrum(fft_signal, n);

    // Clean up
    fftw_destroy_plan(plan);
    free(signal);
    fftw_free(fft_signal);

    return 0;
}