//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: ephemeral
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <time.h>
#include <assert.h>

#define N 1024
#define M 100

#define RANDOM_MAX  2147483647
#define RANDOM_SEED 12345

int main() {
    unsigned char image[N][N];
    float watermark[M][M];
    unsigned char watermarked_image[N][N];

    // Initialize the random number generator
    srand(RANDOM_SEED);

    // Generate the original image
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            image[i][j] = (unsigned char) (rand() % 256);
        }
    }

    // Generate the watermark
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++) {
            watermark[i][j] = (float) (rand() % 256) / 255.0;
        }
    }

    // Watermark the image
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            watermarked_image[i][j] = image[i][j] + (watermark[i % M][j % M] * 10.0);
        }
    }

    // Save the watermarked image
    FILE *fp = fopen("watermarked_image.png", "wb");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }
    fwrite(watermarked_image, sizeof(unsigned char), N * N, fp);
    fclose(fp);

    // Recover the watermark
    float recovered_watermark[M][M];
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++) {
            recovered_watermark[i][j] = (float) (watermarked_image[i * N / M][j * N / M] - image[i * N / M][j * N / M]) / 10.0;
        }
    }

    // Check if the recovered watermark is similar to the original watermark
    float error = 0.0;
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++) {
            error += fabs(recovered_watermark[i][j] - watermark[i][j]);
        }
    }
    error /= (M * M);

    printf("The error between the original watermark and the recovered watermark is %f\n", error);

    return EXIT_SUCCESS;
}