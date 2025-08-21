//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <complex.h>

// Embed the watermark into the image
void embedWatermark(double complex *image, double complex *watermark, int size) {
    for (int i = 0; i < size; i++) {
        image[i] += watermark[i] * 0.1; // Adjust the scaling factor for desired strength
    }
}

// Extract the watermark from the watermarked image
void extractWatermark(double complex *image, double complex *watermark, int size) {
    for (int i = 0; i < size; i++) {
        watermark[i] = (image[i] - image[0]) / 0.1; // Assume the first pixel is clean
    }
}

// Calculate the correlation between the extracted watermark and the original watermark
double calculateCorrelation(double complex *watermark1, double complex *watermark2, int size) {
    double realSum = 0, imagSum = 0;
    for (int i = 0; i < size; i++) {
        realSum += creal(watermark1[i]) * creal(watermark2[i]);
        imagSum += cimag(watermark1[i]) * cimag(watermark2[i]);
    }
    double magnitude1 = 0, magnitude2 = 0;
    for (int i = 0; i < size; i++) {
        magnitude1 += creal(watermark1[i]) * creal(watermark1[i]) + cimag(watermark1[i]) * cimag(watermark1[i]);
        magnitude2 += creal(watermark2[i]) * creal(watermark2[i]) + cimag(watermark2[i]) * cimag(watermark2[i]);
    }
    return (realSum + imagSum) / sqrt(magnitude1 * magnitude2);
}

int main() {
    // Generate a random image (represented as an array of complex numbers)
    int size = 1000;
    double complex *image = (double complex *)malloc(size * sizeof(double complex));
    for (int i = 0; i < size; i++) {
        image[i] = (double)rand() / RAND_MAX + I * (double)rand() / RAND_MAX;
    }

    // Generate a random watermark (represented as an array of complex numbers)
    double complex *watermark = (double complex *)malloc(size * sizeof(double complex));
    for (int i = 0; i < size; i++) {
        watermark[i] = (double)rand() / RAND_MAX + I * (double)rand() / RAND_MAX;
    }

    // Embed the watermark into the image
    embedWatermark(image, watermark, size);

    // Extract the watermark from the watermarked image
    double complex *extractedWatermark = (double complex *)malloc(size * sizeof(double complex));
    extractWatermark(image, extractedWatermark, size);

    // Calculate the correlation between the extracted watermark and the original watermark
    double correlation = calculateCorrelation(watermark, extractedWatermark, size);

    // Print the correlation value
    printf("Correlation: %f\n", correlation);

    // Free the allocated memory
    free(image);
    free(watermark);
    free(extractedWatermark);

    return 0;
}