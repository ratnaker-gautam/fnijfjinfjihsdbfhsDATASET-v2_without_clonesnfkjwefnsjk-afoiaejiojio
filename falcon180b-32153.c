//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256
#define MAX_VALUE 255
#define MIN_VALUE 1

int main() {
    int i, j, k;
    int watermark[WIDTH][HEIGHT];
    int cover[WIDTH][HEIGHT];
    int stego[WIDTH][HEIGHT];
    double alpha;

    // Initialize watermark and cover images
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (i == 0 && j == 0) {
                watermark[i][j] = 0;
            } else {
                watermark[i][j] = MIN_VALUE + rand() % (MAX_VALUE - MIN_VALUE);
            }

            cover[i][j] = MIN_VALUE + rand() % (MAX_VALUE - MIN_VALUE);
        }
    }

    // Embed watermark into cover image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            // Determine embedding strength
            alpha = (double)watermark[i][j] / MAX_VALUE;

            // Add watermark pixel to cover pixel
            stego[i][j] = cover[i][j] + alpha * (watermark[i][j] - cover[i][j]);

            // Clamp stego pixel to valid range
            if (stego[i][j] < MIN_VALUE) {
                stego[i][j] = MIN_VALUE;
            } else if (stego[i][j] > MAX_VALUE) {
                stego[i][j] = MAX_VALUE;
            }
        }
    }

    // Save stego image
    FILE *fp = fopen("stego.bmp", "wb");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            fprintf(fp, "%c", stego[i][j]);
        }
    }

    fclose(fp);

    return 0;
}