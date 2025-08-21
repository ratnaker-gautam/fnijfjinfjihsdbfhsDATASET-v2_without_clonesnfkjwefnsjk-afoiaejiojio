//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 8  // Number of input samples

void fft(double* xr, double* xi, int n);
void fft_recursive(double* xr, double* xi, int n, int step);
void print_complex_array(double* real, double* imag, int n);

int main() {
    double XR[N], XI[N];
    
    // Create a sample signal
    for (int i = 0; i < N; i++) {
        XR[i] = sin(2 * M_PI * i / N);  // Real part, sinusoidal signal
        XI[i] = 0;                       // Imaginary part
    }
    
    printf("Sample Input Signal:\n");
    print_complex_array(XR, XI, N);
    
    // Perform FFT on the sample signal
    fft(XR, XI, N);
    
    printf("\nFFT Result:\n");
    print_complex_array(XR, XI, N);
    
    return 0;
}

void fft(double* xr, double* xi, int n) {
    if (n <= 1) return;
    fft_recursive(xr, xi, n, 1);
}

void fft_recursive(double* xr, double* xi, int n, int step) {
    if (n <= 1) return;

    // Divide step into even and odd parts
    fft_recursive(xr, xi, n / 2, step * 2);
    fft_recursive(xr + step, xi + step, n / 2, step * 2);

    // Combine
    for (int k = 0; k < n / 2; k++) {
        double tpre = xr[k];       // Temporary variable for real part
        double tim = xi[k];       // Temporary variable for imaginary part
        double angle = -2 * M_PI * k / n;
        double wR = cos(angle);   // Real part of the twiddle factor
        double wI = sin(angle);   // Imaginary part of the twiddle factor
        
        xr[k] = tpre + (xr[k + n / 2] * wR - xi[k + n / 2] * wI);
        xi[k] = tim + (xi[k + n / 2] * wR + xr[k + n / 2] * wI);
    }
}

void print_complex_array(double* real, double* imag, int n) {
    for (int i = 0; i < n; i++) {
        printf("X[%d] = %.3f + %.3fi\n", i, real[i], imag[i]);
    }
}