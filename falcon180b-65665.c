//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 256 // Number of pixels in the image
#define M 16 // Number of bits in the binary message
#define W 8 // Width of the watermark

// Function to generate a pseudo-random binary sequence
void generate_key(int key[], int length) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < length; i++) {
        key[i] = rand() % 2;
    }
}

// Function to embed the watermark in the image
void embed_watermark(int image[][N], int key[], int watermark[]) {
    int i, j, k;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            for (k = 0; k < W; k++) {
                if (key[k] == 1) {
                    image[i][j] += watermark[k];
                }
            }
        }
    }
}

// Function to extract the watermark from the image
void extract_watermark(int image[][N], int key[], int watermark[]) {
    int i, j, k;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            for (k = 0; k < W; k++) {
                if (key[k] == 1) {
                    watermark[k] += image[i][j];
                }
            }
        }
    }
}

int main() {
    int image[N][N], key[M], watermark[M];
    int i, j;

    // Initialize the image with random values
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Generate a pseudo-random binary sequence as the watermark
    generate_key(watermark, M);

    // Embed the watermark in the image
    embed_watermark(image, watermark, key);

    // Print the watermarked image
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // Extract the watermark from the image
    extract_watermark(image, key, watermark);

    // Print the extracted watermark
    for (i = 0; i < M; i++) {
        printf("%d ", watermark[i]);
    }

    return 0;
}