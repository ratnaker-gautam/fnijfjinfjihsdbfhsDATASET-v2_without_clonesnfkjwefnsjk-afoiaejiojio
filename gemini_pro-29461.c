//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <fftw3.h>

// 2D Discrete Fourier Transform (DFT) Size
#define DFT_SIZE 512

// Watermark Signal Parameters
#define WATERMARK_FREQUENCY 0.05
#define WATERMARK_AMPLITUDE 0.1

// Input Image File Name
#define INPUT_IMAGE_FILE "lena.png"

// Output Watermarked Image File Name
#define OUTPUT_IMAGE_FILE "lena_watermarked.png"

// Function to Perform 2D DFT
void dft2d(fftw_complex *data, fftw_complex *out, int size) {

    // Create FFTW Plan
    fftw_plan plan = fftw_plan_dft_2d(size, size, data, out, FFTW_FORWARD, FFTW_ESTIMATE);

    // Execute FFTW Plan
    fftw_execute(plan);

    // Destroy FFTW Plan
    fftw_destroy_plan(plan);
}

// Function to Perform Inverse 2D DFT (IDFT)
void idft2d(fftw_complex *data, fftw_complex *out, int size) {

    // Create FFTW Plan
    fftw_plan plan = fftw_plan_dft_2d(size, size, data, out, FFTW_BACKWARD, FFTW_ESTIMATE);

    // Execute FFTW Plan
    fftw_execute(plan);

    // Normalize IDFT Result
    int n = size * size;
    for (int i = 0; i < n; i++) {
        out[i] /= n;
    }

    // Destroy FFTW Plan
    fftw_destroy_plan(plan);
}

// Function to Embed Watermark into Image
void embed_watermark(unsigned char *image, fftw_complex *dft, int size) {

    // Calculate Watermark Signal Phase
    double phase = 2 * M_PI * WATERMARK_FREQUENCY;

    // Embed Watermark into DFT
    int center_x = size / 2;
    int center_y = size / 2;
    for (int x = center_x - 100; x <= center_x + 100; x++) {
        for (int y = center_y - 100; y <= center_y + 100; y++) {
            int index = x * size + y;
            dft[index] += WATERMARK_AMPLITUDE * cexp(I * phase);
        }
    }
}

// Function to Extract Watermark from Image
int extract_watermark(fftw_complex *dft, int size) {

    // Extract Watermark Signal Phase
    double phase = 2 * M_PI * WATERMARK_FREQUENCY;

    // Calculate Watermark Signal Magnitude
    int center_x = size / 2;
    int center_y = size / 2;
    double magnitude = 0;
    for (int x = center_x - 100; x <= center_x + 100; x++) {
        for (int y = center_y - 100; y <= center_y + 100; y++) {
            int index = x * size + y;
            magnitude += cabs(dft[index] - WATERMARK_AMPLITUDE * cexp(I * phase));
        }
    }

    // Check if Watermark is Present
    if (magnitude < 1e-6) {
        return 0;
    } else {
        return 1;
    }
}

// Main Function
int main() {

    // Read Input Image
    FILE *image_file = fopen(INPUT_IMAGE_FILE, "rb");
    if (!image_file) {
        fprintf(stderr, "Error opening input image file.\n");
        return EXIT_FAILURE;
    }
    
    unsigned char *image = (unsigned char *)malloc(DFT_SIZE * DFT_SIZE);
    fread(image, sizeof(unsigned char), DFT_SIZE * DFT_SIZE, image_file);
    fclose(image_file);

    // Convert Image to Float Array
    float *image_float = (float *)malloc(DFT_SIZE * DFT_SIZE * sizeof(float));
    for (int i = 0; i < DFT_SIZE * DFT_SIZE; i++) {
        image_float[i] = (float)image[i];
    }

    // Create FFTW Complex Arrays
    fftw_complex *data_in = (fftw_complex *)malloc(DFT_SIZE * DFT_SIZE * sizeof(fftw_complex));
    fftw_complex *data_out = (fftw_complex *)malloc(DFT_SIZE * DFT_SIZE * sizeof(fftw_complex));

    // Copy Float Array to FFTW Complex Array
    for (int i = 0; i < DFT_SIZE * DFT_SIZE; i++) {
        data_in[i] = image_float[i];
    }

    // Perform 2D DFT
    dft2d(data_in, data_out, DFT_SIZE);

    // Embed Watermark into DFT
    embed_watermark(image, data_out, DFT_SIZE);

    // Perform Inverse 2D DFT
    idft2d(data_out, data_in, DFT_SIZE);

    // Convert FFTW Complex Array to Float Array
    for (int i = 0; i < DFT_SIZE * DFT_SIZE; i++) {
        image_float[i] = creal(data_in[i]);
    }

    // Convert Float Array to Image
    for (int i = 0; i < DFT_SIZE * DFT_SIZE; i++) {
        image[i] = (unsigned char)(image_float[i]);
    }

    // Check if Watermark is Present
    int watermark_present = extract_watermark(data_out, DFT_SIZE);
    printf("Watermark Presence: %s\n", watermark_present ? "Yes" : "No");

    // Write Watermarked Image to File
    FILE *output_file = fopen(OUTPUT_IMAGE_FILE, "wb");
    if (!output_file) {
        fprintf(stderr, "Error opening output image file.\n");
        return EXIT_FAILURE;
    }
    fwrite(image, sizeof(unsigned char), DFT_SIZE * DFT_SIZE, output_file);
    fclose(output_file);

    // Free Allocated Memory
    free(image);
    free(image_float);
    free(data_in);
    free(data_out);

    return EXIT_SUCCESS;
}