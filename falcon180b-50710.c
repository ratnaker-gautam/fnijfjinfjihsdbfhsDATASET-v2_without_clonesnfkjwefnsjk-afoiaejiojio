//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // number of samples
#define fs 44100 // sampling frequency in Hz
#define fc 1000 // cutoff frequency in Hz
#define pi 3.14159265358979323846 // value of pi

/* function to generate a sine wave */
void sine_wave(double *signal, double freq, double duration)
{
    int i;
    double t = 0.0;
    double sample_rate = 44100.0;
    double amplitude = 0.5;
    double phase = 0.0;
    for (i = 0; i < N; i++)
    {
        t += 1.0 / sample_rate;
        signal[i] = amplitude * sin(2.0 * pi * freq * t + phase);
    }
}

/* function to apply a low-pass filter */
void low_pass_filter(double *signal, int n)
{
    double b0 = 1.0;
    double b1 = -2.0;
    double a1 = 1.0;
    double y[n];
    y[0] = signal[0];
    for (int i = 1; i < n; i++)
    {
        y[i] = b0 * signal[i] + b1 * signal[i-1] - a1 * y[i-1];
    }
    for (int i = 0; i < n; i++)
    {
        signal[i] = y[i];
    }
}

/* function to apply a high-pass filter */
void high_pass_filter(double *signal, int n)
{
    double b0 = 1.0;
    double b1 = -2.0;
    double a1 = 1.0;
    double y[n];
    y[0] = signal[0];
    for (int i = 1; i < n; i++)
    {
        y[i] = b0 * signal[i] - b1 * signal[i-1] + a1 * y[i-1];
    }
    for (int i = 0; i < n; i++)
    {
        signal[i] = y[i];
    }
}

int main()
{
    double signal[N];
    double filtered_signal[N];
    double cutoff_freq = fs / 2.0; // Nyquist frequency
    double freq = 1000.0; // frequency of the sine wave
    double duration = 5.0; // duration of the sine wave

    /* generate a sine wave */
    sine_wave(signal, freq, duration);

    /* apply a low-pass filter */
    low_pass_filter(signal, N);

    /* apply a high-pass filter */
    high_pass_filter(signal, N);

    /* save the results to a file */
    FILE *fp;
    fp = fopen("filter_output.txt", "w");
    for (int i = 0; i < N; i++)
    {
        fprintf(fp, "%f\n", signal[i]);
    }
    fclose(fp);

    return 0;
}