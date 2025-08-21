//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#define PI 3.14159265358979323846

// Function to generate a sinusoidal signal
double generate_sinusoid(double freq, double amp, double phase, double t) {
    return amp * sin(2 * PI * freq * t + phase);
}

// Function to perform convolution of two signals
void convolution(double *x, int nx, double *h, int nh, double *y, int ny) {
    // Check if the lengths of the signals are valid
    if (nx <= 0 || nh <= 0 || ny != nx + nh - 1) {
        printf("Error: Invalid signal lengths for convolution.\n");
        return;
    }

    // Perform convolution using the overlap-add method
    for (int n = 0; n < ny; n++) {
        y[n] = 0.0;
        for (int i = 0; i < nx; i++) {
            if (n - i >= 0 && n - i < nh) {
                y[n] += x[i] * h[n - i];
            }
        }
    }
}

// Function to plot a signal using gnuplot
void plot_signal(double *signal, int signal_length, char *filename) {
    // Open a pipe to gnuplot
    FILE *gnuplot = popen("gnuplot", "w");

    // Prepare the gnuplot script
    char *script = malloc(sizeof(char) * 1024);
    sprintf(script, "set terminal png\nset output \"%s\"\nset title \"%s\"\nplot '-' with lines\n", filename, filename);

    // Send the script to gnuplot
    fprintf(gnuplot, "%s", script);

    // Send the signal data to gnuplot
    for (int i = 0; i < signal_length; i++) {
        fprintf(gnuplot, "%d %lf\n", i, signal[i]);
    }

    // Close the pipe to gnuplot
    pclose(gnuplot);
    free(script);
}

int main() {
    // Define the signal parameters
    double freq = 100.0;        // Signal frequency in Hz
    double amp = 1.0;          // Signal amplitude
    double phase = 0.0;        // Signal phase in radians
    double duration = 1.0;      // Signal duration in seconds
    int sample_rate = 1000;    // Signal sampling rate in Hz

    // Generate a time vector
    int num_samples = duration * sample_rate;
    double *t = malloc(sizeof(double) * num_samples);
    for (int i = 0; i < num_samples; i++) {
        t[i] = i / (double)sample_rate;
    }

    // Generate a sinusoidal signal
    double *x = malloc(sizeof(double) * num_samples);
    for (int i = 0; i < num_samples; i++) {
        x[i] = generate_sinusoid(freq, amp, phase, t[i]);
    }

    // Generate an impulse response for a low-pass filter
    int filter_order = 10;
    double cutoff_freq = 100.0;
    double *h = malloc(sizeof(double) * filter_order);
    for (int i = 0; i < filter_order; i++) {
        double omega = PI * (2 * i + 1) / (2 * filter_order);
        if (omega <= PI * cutoff_freq / sample_rate) {
            h[i] = 1.0;
        } else {
            h[i] = 0.0;
        }
    }

    // Perform convolution of the signal with the filter impulse response
    int output_length = num_samples + filter_order - 1;
    double *y = malloc(sizeof(double) * output_length);
    convolution(x, num_samples, h, filter_order, y, output_length);

    // Plot the input signal and the filtered output signal
    plot_signal(x, num_samples, "input_signal.png");
    plot_signal(y, output_length, "filtered_signal.png");

    // Free the allocated memory
    free(t);
    free(x);
    free(h);
    free(y);

    return 0;
}