//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: statistical
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// Generate a random complex number with a given mean and standard deviation
complex double generate_complex_number(double mean_real, double std_dev_real, double mean_imag, double std_dev_imag) {
    double real_part = mean_real + std_dev_real * sqrt(-2.0 * log(drand48())) * cos(2.0 * M_PI * drand48());
    double imag_part = mean_imag + std_dev_imag * sqrt(-2.0 * log(drand48())) * sin(2.0 * M_PI * drand48());
    return real_part + imag_part * I;
}

// Calculate the mean and standard deviation of a complex array
void calculate_mean_and_std_dev(complex double *array, int length, double *mean_real, double *std_dev_real, double *mean_imag, double *std_dev_imag) {
    double sum_real = 0.0, sum_imag = 0.0;
    for (int i = 0; i < length; i++) {
        sum_real += creal(array[i]);
        sum_imag += cimag(array[i]);
    }

    *mean_real = sum_real / length;
    *mean_imag = sum_imag / length;

    double variance_real = 0.0, variance_imag = 0.0;
    for (int i = 0; i < length; i++) {
        variance_real += pow(creal(array[i]) - *mean_real, 2.0);
        variance_imag += pow(cimag(array[i]) - *mean_imag, 2.0);
    }

    *std_dev_real = sqrt(variance_real / length);
    *std_dev_imag = sqrt(variance_imag / length);
}

int main() {
    // Create an array of 100 random complex numbers
    const int length = 100;
    complex double array[length];
    for (int i = 0; i < length; i++) {
        array[i] = generate_complex_number(0.0, 1.0, 0.0, 1.0);
    }

    // Calculate the mean and standard deviation of the array
    double mean_real, std_dev_real, mean_imag, std_dev_imag;
    calculate_mean_and_std_dev(array, length, &mean_real, &std_dev_real, &mean_imag, &std_dev_imag);

    // Print the mean and standard deviation
    printf("Mean (real): %f\n", mean_real);
    printf("Standard deviation (real): %f\n", std_dev_real);
    printf("Mean (imaginary): %f\n", mean_imag);
    printf("Standard deviation (imaginary): %f\n", std_dev_imag);

    return 0;
}