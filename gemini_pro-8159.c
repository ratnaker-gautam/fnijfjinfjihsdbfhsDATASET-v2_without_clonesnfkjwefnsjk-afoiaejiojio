//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: complex
#include <complex.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

// A complex-valued discrete-time Fourier transform (DTFT)
// This function takes a complex-valued input signal x[n] of length N and returns its DTFT X(f)
complex double *dtft(const complex double *x, size_t N) {
    complex double *X = malloc(N * sizeof(complex double));
    for (size_t k = 0; k < N; k++) {
        X[k] = 0;
        for (size_t n = 0; n < N; n++) {
            X[k] += x[n] * cexp(-I * 2 * M_PI * k * n / N);
        }
    }
    return X;
}

// A complex-valued inverse discrete-time Fourier transform (IDTFT)
// This function takes a complex-valued input signal X(f) of length N and returns its IDTFT x[n]
complex double *idtft(const complex double *X, size_t N) {
    complex double *x = malloc(N * sizeof(complex double));
    for (size_t n = 0; n < N; n++) {
        x[n] = 0;
        for (size_t k = 0; k < N; k++) {
            x[n] += X[k] * cexp(I * 2 * M_PI * k * n / N);
        }
    }
    return x;
}

// A complex-valued convolution of two signals
// This function takes two complex-valued input signals x[n] and h[n] of length N and returns their convolution y[n]
complex double *convolution(const complex double *x, const complex double *h, size_t N) {
    complex double *y = malloc(2 * N - 1 * sizeof(complex double));
    for (size_t n = 0; n < 2 * N - 1; n++) {
        y[n] = 0;
        for (size_t k = 0; k < N; k++) {
            if (n - k >= 0 && n - k < N) {
                y[n] += x[k] * h[n - k];
            }
        }
    }
    return y;
}

// A complex-valued correlation of two signals
// This function takes two complex-valued input signals x[n] and h[n] of length N and returns their correlation y[n]
complex double *correlation(const complex double *x, const complex double *h, size_t N) {
    complex double *y = malloc(2 * N - 1 * sizeof(complex double));
    for (size_t n = 0; n < 2 * N - 1; n++) {
        y[n] = 0;
        for (size_t k = 0; k < N; k++) {
            if (n - k >= 0 && n - k < N) {
                y[n] += conj(x[k]) * h[n - k];
            }
        }
    }
    return y;
}

// A complex-valued downsampling function
// This function takes a complex-valued input signal x[n] of length N and returns its downsampled version y[n]
complex double *downsample(const complex double *x, size_t N) {
    complex double *y = malloc(N / 2 * sizeof(complex double));
    for (size_t n = 0; n < N / 2; n++) {
        y[n] = x[2 * n];
    }
    return y;
}

// A complex-valued upsampling function
// This function takes a complex-valued input signal x[n] of length N and returns its upsampled version y[n]
complex double *upsample(const complex double *x, size_t N) {
    complex double *y = malloc(2 * N * sizeof(complex double));
    for (size_t n = 0; n < 2 * N; n++) {
        if (n % 2 == 0) {
            y[n] = x[n / 2];
        } else {
            y[n] = 0;
        }
    }
    return y;
}

int main() {
    // Define a complex-valued input signal x[n]
    size_t N = 1024;
    complex double *x = malloc(N * sizeof(complex double));
    for (size_t n = 0; n < N; n++) {
        x[n] = cexp(I * 2 * M_PI * n / N);
    }

    // Compute the DTFT of x[n]
    complex double *X = dtft(x, N);

    // Compute the IDTFT of X(f)
    complex double *x_recovered = idtft(X, N);

    // Compute the convolution of x[n] with itself
    complex double *y = convolution(x, x, N);

    // Compute the correlation of x[n] with itself
    complex double *z = correlation(x, x, N);

    // Downsample x[n] by a factor of 2
    complex double *x_downsampled = downsample(x, N);

    // Upsample x[n] by a factor of 2
    complex double *x_upsampled = upsample(x, N);

    // Print the results
    printf("Input signal x[n]:\n");
    for (size_t n = 0; n < N; n++) {
        printf("%f + %fi\n", creal(x[n]), cimag(x[n]));
    }

    printf("DTFT of x[n]:\n");
    for (size_t k = 0; k < N; k++) {
        printf("%f + %fi\n", creal(X[k]), cimag(X[k]));
    }

    printf("IDTFT of X(f):\n");
    for (size_t n = 0; n < N; n++) {
        printf("%f + %fi\n", creal(x_recovered[n]), cimag(x_recovered[n]));
    }

    printf("Convolution of x[n] with itself:\n");
    for (size_t n = 0; n < 2 * N - 1; n++) {
        printf("%f + %fi\n", creal(y[n]), cimag(y[n]));
    }

    printf("Correlation of x[n] with itself:\n");
    for (size_t n = 0; n < 2 * N - 1; n++) {
        printf("%f + %fi\n", creal(z[n]), cimag(z[n]));
    }

    printf("Downsampled x[n]:\n");
    for (size_t n = 0; n < N / 2; n++) {
        printf("%f + %fi\n", creal(x_downsampled[n]), cimag(x_downsampled[n]));
    }

    printf("Upsampled x[n]:\n");
    for (size_t n = 0; n < 2 * N; n++) {
        printf("%f + %fi\n", creal(x_upsampled[n]), cimag(x_upsampled[n]));
    }

    // Free the allocated memory
    free(x);
    free(X);
    free(x_recovered);
    free(y);
    free(z);
    free(x_downsampled);
    free(x_upsampled);

    return 0;
}