//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: retro
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <complex.h>

// Define the watermark image dimensions
#define WM_WIDTH  64
#define WM_HEIGHT 64

// Define the host image dimensions
#define HOST_WIDTH  512
#define HOST_HEIGHT 512

// Define the watermark embedding strength
#define STRENGTH 0.1

// Define the watermark extraction threshold
#define THRESHOLD 0.5

// Define the number of iterations for the gradient descent algorithm
#define ITERATIONS 1000

// Load the watermark image from file
unsigned char *load_watermark(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening watermark file");
        exit(EXIT_FAILURE);
    }

    unsigned char *watermark = malloc(WM_WIDTH * WM_HEIGHT);
    if (watermark == NULL) {
        perror("Error allocating memory for watermark");
        exit(EXIT_FAILURE);
    }

    fread(watermark, 1, WM_WIDTH * WM_HEIGHT, fp);
    fclose(fp);

    return watermark;
}

// Load the host image from file
unsigned char *load_host(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening host file");
        exit(EXIT_FAILURE);
    }

    unsigned char *host = malloc(HOST_WIDTH * HOST_HEIGHT);
    if (host == NULL) {
        perror("Error allocating memory for host");
        exit(EXIT_FAILURE);
    }

    fread(host, 1, HOST_WIDTH * HOST_HEIGHT, fp);
    fclose(fp);

    return host;
}

// Embed the watermark into the host image
void embed_watermark(unsigned char *host, unsigned char *watermark) {
    // Convert the watermark to a complex array
    complex double *watermark_complex = malloc(WM_WIDTH * WM_HEIGHT * sizeof(complex double));
    if (watermark_complex == NULL) {
        perror("Error allocating memory for watermark complex array");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < WM_WIDTH * WM_HEIGHT; i++) {
        watermark_complex[i] = watermark[i] / 255.0 + I * 0.0;
    }

    // Perform the gradient descent algorithm to embed the watermark
    for (int iteration = 0; iteration < ITERATIONS; iteration++) {
        // Calculate the gradient of the host image
        complex double *gradient = malloc(HOST_WIDTH * HOST_HEIGHT * sizeof(complex double));
        if (gradient == NULL) {
            perror("Error allocating memory for gradient array");
            exit(EXIT_FAILURE);
        }

        for (int i = 0; i < HOST_WIDTH * HOST_HEIGHT; i++) {
            gradient[i] = 0.0;
            if (i % HOST_WIDTH != 0) {
                gradient[i] -= conj(host[i - 1]) / 2.0;
            }
            if (i % HOST_WIDTH != HOST_WIDTH - 1) {
                gradient[i] -= conj(host[i + 1]) / 2.0;
            }
            if (i / HOST_WIDTH != 0) {
                gradient[i] -= conj(host[i - HOST_WIDTH]) / 2.0;
            }
            if (i / HOST_WIDTH != HOST_HEIGHT - 1) {
                gradient[i] -= conj(host[i + HOST_WIDTH]) / 2.0;
            }
        }

        // Update the host image
        for (int i = 0; i < HOST_WIDTH * HOST_HEIGHT; i++) {
            host[i] = (unsigned char)round(creal(host[i] - STRENGTH * gradient[i] * watermark_complex[i / HOST_WIDTH * WM_WIDTH + i % HOST_WIDTH]));
        }

        free(gradient);
    }

    free(watermark_complex);
}

// Extract the watermark from the host image
unsigned char *extract_watermark(unsigned char *host) {
    // Convert the host image to a complex array
    complex double *host_complex = malloc(HOST_WIDTH * HOST_HEIGHT * sizeof(complex double));
    if (host_complex == NULL) {
        perror("Error allocating memory for host complex array");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < HOST_WIDTH * HOST_HEIGHT; i++) {
        host_complex[i] = host[i] / 255.0 + I * 0.0;
    }

    // Calculate the correlation between the host image and the watermark
    complex double *correlation = malloc(WM_WIDTH * WM_HEIGHT * sizeof(complex double));
    if (correlation == NULL) {
        perror("Error allocating memory for correlation array");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < WM_WIDTH * WM_HEIGHT; i++) {
        correlation[i] = 0.0;
        for (int j = 0; j < HOST_WIDTH * HOST_HEIGHT; j++) {
            correlation[i] += conj(host_complex[j]) * host_complex[j + i / HOST_WIDTH * WM_WIDTH + i % HOST_WIDTH];
        }
    }

    // Binarize the correlation
    unsigned char *watermark_extracted = malloc(WM_WIDTH * WM_HEIGHT);
    if (watermark_extracted == NULL) {
        perror("Error allocating memory for watermark extracted array");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < WM_WIDTH * WM_HEIGHT; i++) {
        watermark_extracted[i] = creal(correlation[i]) > THRESHOLD ? 255 : 0;
    }

    free(correlation);
    free(host_complex);

    return watermark_extracted;
}

// Save the watermark image to file
void save_watermark(const char *filename, unsigned char *watermark) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Error opening watermark file");
        exit(EXIT_FAILURE);
    }

    fwrite(watermark, 1, WM_WIDTH * WM_HEIGHT, fp);
    fclose(fp);
}

// Save the host image to file
void save_host(const char *filename, unsigned char *host) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Error opening host file");
        exit(EXIT_FAILURE);
    }

    fwrite(host, 1, HOST_WIDTH * HOST_HEIGHT, fp);
    fclose(fp);
}

// Main function
int main(int argc, char **argv) {
    // Check the command line arguments
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <watermark file> <host file> <output file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Load the watermark image
    unsigned char *watermark = load_watermark(argv[1]);

    // Load the host image
    unsigned char *host = load_host(argv[2]);

    // Embed the watermark into the host image
    embed_watermark(host, watermark);

    // Save the watermarked host image
    save_host(argv[3], host);

    // Extract the watermark from the watermarked host image
    unsigned char *watermark_extracted = extract_watermark(host);

    // Save the extracted watermark image
    save_watermark("extracted_watermark.pgm", watermark_extracted);

    free(host);
    free(watermark);
    free(watermark_extracted);

    return EXIT_SUCCESS;
}