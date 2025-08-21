//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 512
#define HEIGHT 512
#define BLOCK_SIZE 64
#define MAX_INTENSITY 255
#define THRESHOLD 0.5
#define MAX_HISTOGRAM_SIZE 256

int main() {
    srand(time(NULL));

    // Generate watermark
    char watermark[MAX_HISTOGRAM_SIZE];
    for (int i = 0; i < MAX_HISTOGRAM_SIZE; i++) {
        watermark[i] = rand() % 26 + 'A';
    }

    // Generate image
    int image[WIDTH][HEIGHT];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[x][y] = rand() % MAX_INTENSITY;
        }
    }

    // Embed watermark
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int value = image[x][y];
            if (value > THRESHOLD) {
                int index = value % MAX_HISTOGRAM_SIZE;
                image[x][y] += watermark[index] - 'A' + 1;
            }
        }
    }

    // Save image
    FILE *fp = fopen("watermarked.bmp", "wb");
    fprintf(fp, "BM\n");
    fprintf(fp, "%d %d\n", WIDTH, HEIGHT);
    fprintf(fp, "%d\n", 0);
    fprintf(fp, "%d\n", 54);
    for (int y = HEIGHT - 1; y >= 0; y--) {
        for (int x = 0; x < WIDTH; x++) {
            fprintf(fp, "%c", image[x][y]);
        }
    }
    fclose(fp);

    return 0;
}