//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// Function to generate a watermark
complex *generate_watermark(int size) {
    complex *watermark = malloc(size * sizeof(complex));
    for (int i = 0; i < size; i++) {
        watermark[i] = cexp(2 * M_PI * I * i / size);
    }
    return watermark;
}

// Function to embed a watermark in an image
void embed_watermark(complex *image, complex *watermark, int size) {
    for (int i = 0; i < size; i++) {
        image[i] += watermark[i] * 0.001;
    }
}

// Function to extract a watermark from an image
complex *extract_watermark(complex *image, complex *watermark, int size) {
    complex *extracted_watermark = malloc(size * sizeof(complex));
    for (int i = 0; i < size; i++) {
        extracted_watermark[i] = conj(watermark[i]) * image[i];
    }
    return extracted_watermark;
}

// Function to calculate the correlation between two watermarks
double calculate_correlation(complex *watermark1, complex *watermark2, int size) {
    double correlation = 0;
    for (int i = 0; i < size; i++) {
        correlation += creal(watermark1[i] * conj(watermark2[i]));
    }
    return correlation / size;
}

// Main function
int main() {
    // Generate a watermark
    int size = 100;
    complex *watermark = generate_watermark(size);

    // Generate an image
    complex *image = malloc(size * sizeof(complex));
    for (int i = 0; i < size; i++) {
        image[i] = cexp(I * i);
    }

    // Embed the watermark in the image
    embed_watermark(image, watermark, size);

    // Extract the watermark from the image
    complex *extracted_watermark = extract_watermark(image, watermark, size);

    // Calculate the correlation between the original watermark and the extracted watermark
    double correlation = calculate_correlation(watermark, extracted_watermark, size);

    // Print the correlation
    printf("Correlation: %f\n", correlation);

    return 0;
}