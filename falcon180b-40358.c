//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WATERMARK_SIZE 512

// Function to generate watermark
void generate_watermark(double *watermark, int watermark_size) {
    for (int i = 0; i < watermark_size; i++) {
        watermark[i] = rand() % 2;
    }
}

// Function to embed watermark
void embed_watermark(double *host, double *watermark, int host_size, int watermark_size) {
    for (int i = 0; i < host_size; i++) {
        host[i] += watermark[i % watermark_size];
    }
}

// Function to extract watermark
void extract_watermark(double *host, double *watermark, int host_size, int watermark_size) {
    for (int i = 0; i < watermark_size; i++) {
        watermark[i] = (host[i] - host[(i + watermark_size - 1) % host_size]) / host_size;
    }
}

int main() {
    double host[WATERMARK_SIZE];
    double watermark[WATERMARK_SIZE];

    // Generate host signal
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        host[i] = sin(2 * M_PI * i / (double)WATERMARK_SIZE);
    }

    // Generate watermark
    generate_watermark(watermark, WATERMARK_SIZE);

    // Embed watermark
    embed_watermark(host, watermark, WATERMARK_SIZE, WATERMARK_SIZE);

    // Add noise
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        host[i] += rand() % 6 - 3;
    }

    // Extract watermark
    double extracted_watermark[WATERMARK_SIZE];
    extract_watermark(host, extracted_watermark, WATERMARK_SIZE, WATERMARK_SIZE);

    // Compare original and extracted watermarks
    int correct = 0;
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        if (watermark[i] == extracted_watermark[i]) {
            correct++;
        }
    }

    printf("Correctly extracted watermark: %d/%d\n", correct, WATERMARK_SIZE);

    return 0;
}