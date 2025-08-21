//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 512
#define HEIGHT 512
#define SIZE (WIDTH * HEIGHT)
#define MAX_VALUE 255

unsigned char image[SIZE];
unsigned char watermark[SIZE];

void generateWatermark() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            watermark[i * HEIGHT + j] = rand() % MAX_VALUE;
        }
    }
}

void embedWatermark(unsigned char *host, unsigned char *watermark, int strength) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int index = i * HEIGHT + j;
            host[index] += strength * watermark[index];
            if (host[index] > MAX_VALUE) {
                host[index] = MAX_VALUE;
            } else if (host[index] < 0) {
                host[index] = 0;
            }
        }
    }
}

void extractWatermark(unsigned char *watermarked, unsigned char *watermark, int strength) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int index = i * HEIGHT + j;
            int diff = watermarked[index] - watermark[index];
            if (diff >= strength) {
                printf("1");
            } else {
                printf("0");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generateWatermark();
    embedWatermark(image, watermark, 10);
    extractWatermark(image, watermark, 10);
    return 0;
}