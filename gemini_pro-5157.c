//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <fftw3.h>

// Define the input signal
double *input_signal(int N) {
    double *x = malloc(N * sizeof(double));
    for (int n = 0; n < N; n++) {
        x[n] = sin(2 * M_PI * n / N);
    }
    return x;
}

// Define the filter kernel
double *filter_kernel(int N) {
    double *h = malloc(N * sizeof(double));
    for (int n = 0; n < N; n++) {
        h[n] = 0.5 * (1 + cos(2 * M_PI * n / N));
    }
    return h;
}

// Perform convolution in the frequency domain
double *convolve_fft(double *x, double *h, int N) {
    // Create complex arrays for the input, filter, and output
    fftw_complex *X = fftw_malloc(sizeof(fftw_complex) * N);
    fftw_complex *H = fftw_malloc(sizeof(fftw_complex) * N);
    fftw_complex *Y = fftw_malloc(sizeof(fftw_complex) * N);

    // Copy the input and filter data to the complex arrays
    for (int n = 0; n < N; n++) {
        X[n] = x[n];
        H[n] = h[n];
    }

    // Perform forward FFT on the input and filter
    fftw_plan forward_plan = fftw_plan_dft_1d(N, X, X, FFTW_FORWARD, FFTW_ESTIMATE);
    fftw_execute(forward_plan);
    fftw_destroy_plan(forward_plan);

    for (int n = 0; n < N; n++) {
        H[n] = h[n];
    }

    fftw_plan forward_plan2 = fftw_plan_dft_1d(N, H, H, FFTW_FORWARD, FFTW_ESTIMATE);
    fftw_execute(forward_plan2);
    fftw_destroy_plan(forward_plan2);

    // Multiply the FFTs of the input and filter to get the convolution in the frequency domain
    for (int n = 0; n < N; n++) {
        Y[n] = X[n] * H[n];
    }

    // Perform inverse FFT on the convolution result
    fftw_plan inverse_plan = fftw_plan_dft_1d(N, Y, Y, FFTW_BACKWARD, FFTW_ESTIMATE);
    fftw_execute(inverse_plan);
    fftw_destroy_plan(inverse_plan);

    // Extract the real part of the inverse FFT as the convolution result
    double *y = malloc(N * sizeof(double));
    for (int n = 0; n < N; n++) {
        y[n] = creal(Y[n]) / N;
    }

    // Free the complex arrays
    fftw_free(X);
    fftw_free(H);
    fftw_free(Y);

    return y;
}

// Plot the input signal, filter kernel, and convolution result
void plot(double *x, double *h, double *y, int N) {
    // Create a gnuplot script
    FILE *gp = popen("gnuplot -persist", "w");
    fprintf(gp, "set title \"Convolution in the Frequency Domain\"\n");
    fprintf(gp, "set ylabel \"Amplitude\"\n");
    fprintf(gp, "set xlabel \"Time\"\n");
    fprintf(gp, "plot '-' with lines title \"Input signal\", '-' with lines title \"Filter kernel\", '-' with lines title \"Convolution result\"\n");
    
    // Plot the input signal
    for (int n = 0; n < N; n++) {
        fprintf(gp, "%d %f\n", n, x[n]);
    }
    fprintf(gp, "e\n");

    // Plot the filter kernel
    for (int n = 0; n < N; n++) {
        fprintf(gp, "%d %f\n", n, h[n]);
    }
    fprintf(gp, "e\n");

    // Plot the convolution result
    for (int n = 0; n < N; n++) {
        fprintf(gp, "%d %f\n", n, y[n]);
    }
    fprintf(gp, "e\n");

    // Close the gnuplot script
    pclose(gp);
}

int main() {
    // Define the signal length
    int N = 1024;

    // Generate the input signal
    double *x = input_signal(N);

    // Generate the filter kernel
    double *h = filter_kernel(N);

    // Perform convolution in the frequency domain
    double *y = convolve_fft(x, h, N);

    // Plot the input signal, filter kernel, and convolution result
    plot(x, h, y, N);

    // Free the allocated memory
    free(x);
    free(h);
    free(y);

    return 0;
}