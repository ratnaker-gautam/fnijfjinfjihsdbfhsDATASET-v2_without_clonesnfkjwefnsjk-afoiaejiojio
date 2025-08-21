//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// Define the watermark image size
#define WMARK_WIDTH 16
#define WMARK_HEIGHT 16

// Define the host image size
#define HOST_WIDTH 512
#define HOST_HEIGHT 512

// Define the watermark embedding strength
#define STRENGTH 0.1

// Define the watermark frequency range
#define MIN_FREQ 5
#define MAX_FREQ 15

// Define the DFT and IDFT functions
void dft(double complex *data, int N) {
    for (int k = 0; k < N; k++) {
        double complex sum = 0;
        for (int n = 0; n < N; n++) {
            double complex wn = cexp(-2 * I * M_PI * k * n / N);
            sum += data[n] * wn;
        }
        data[k] = sum;
    }
}

void idft(double complex *data, int N) {
    for (int n = 0; n < N; n++) {
        double complex sum = 0;
        for (int k = 0; k < N; k++) {
            double complex wn = cexp(2 * I * M_PI * k * n / N);
            sum += data[k] * wn;
        }
        data[n] = sum / N;
    }
}

// Define the watermark embedding function
void embed_watermark(double complex *host_data, double complex *watermark_data) {
    // Convert the watermark to the frequency domain
    dft(watermark_data, WMARK_WIDTH * WMARK_HEIGHT);

    // Embed the watermark into the host image
    for (int x = 0; x < HOST_WIDTH; x++) {
        for (int y = 0; y < HOST_HEIGHT; y++) {
            // Calculate the frequency of the pixel
            double freq = sqrt(x * x + y * y);

            // Check if the pixel is within the watermark frequency range
            if (freq >= MIN_FREQ && freq <= MAX_FREQ) {
                // Embed the watermark into the pixel
                host_data[x + y * HOST_WIDTH] += STRENGTH * watermark_data[(int)freq - MIN_FREQ];
            }
        }
    }
}

// Define the watermark extraction function
void extract_watermark(double complex *host_data, double complex *watermark_data) {
    // Convert the host image to the frequency domain
    dft(host_data, HOST_WIDTH * HOST_HEIGHT);

    // Extract the watermark from the host image
    for (int x = 0; x < WMARK_WIDTH; x++) {
        for (int y = 0; y < WMARK_HEIGHT; y++) {
            // Calculate the frequency of the pixel
            double freq = sqrt(x * x + y * y);

            // Check if the pixel is within the watermark frequency range
            if (freq >= MIN_FREQ && freq <= MAX_FREQ) {
                // Extract the watermark from the pixel
                watermark_data[x + y * WMARK_WIDTH] = host_data[(int)freq - MIN_FREQ] / STRENGTH;
            }
        }
    }

    // Convert the watermark to the spatial domain
    idft(watermark_data, WMARK_WIDTH * WMARK_HEIGHT);
}

int main() {
    // Load the host image
    double host_data[HOST_WIDTH * HOST_HEIGHT];
    FILE *host_file = fopen("host.pgm", "rb");
    fread(host_data, sizeof(double), HOST_WIDTH * HOST_HEIGHT, host_file);
    fclose(host_file);

    // Load the watermark image
    double watermark_data[WMARK_WIDTH * WMARK_HEIGHT];
    FILE *watermark_file = fopen("watermark.pgm", "rb");
    fread(watermark_data, sizeof(double), WMARK_WIDTH * WMARK_HEIGHT, watermark_file);
    fclose(watermark_file);

    // Embed the watermark into the host image
    embed_watermark(host_data, watermark_data);

    // Save the watermarked image
    FILE *watermarked_file = fopen("watermarked.pgm", "wb");
    fwrite(host_data, sizeof(double), HOST_WIDTH * HOST_HEIGHT, watermarked_file);
    fclose(watermarked_file);

    // Extract the watermark from the watermarked image
    extract_watermark(host_data, watermark_data);

    // Save the extracted watermark
    FILE *extracted_file = fopen("extracted.pgm", "wb");
    fwrite(watermark_data, sizeof(double), WMARK_WIDTH * WMARK_HEIGHT, extracted_file);
    fclose(extracted_file);

    return 0;
}