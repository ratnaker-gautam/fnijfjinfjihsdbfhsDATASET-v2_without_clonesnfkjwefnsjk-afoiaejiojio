//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define IMAGE_WIDTH 512
#define IMAGE_HEIGHT 512
#define WATERMARK_WIDTH 128
#define WATERMARK_HEIGHT 128
#define MAX_VALUE 255
#define MIN_VALUE 0
#define THRESHOLD 128
#define NUM_OF_WATERMARKS 1

unsigned char image[IMAGE_HEIGHT][IMAGE_WIDTH];
unsigned char watermark[WATERMARK_HEIGHT][WATERMARK_WIDTH];
unsigned char watermarked_image[IMAGE_HEIGHT][IMAGE_WIDTH];

void init_image() {
    int i, j;
    for (i = 0; i < IMAGE_HEIGHT; i++) {
        for (j = 0; j < IMAGE_WIDTH; j++) {
            image[i][j] = rand() % MAX_VALUE;
        }
    }
}

void init_watermark() {
    int i, j;
    for (i = 0; i < WATERMARK_HEIGHT; i++) {
        for (j = 0; j < WATERMARK_WIDTH; j++) {
            watermark[i][j] = rand() % MAX_VALUE;
        }
    }
}

void embed_watermark() {
    int i, j, k;
    for (i = 0; i < IMAGE_HEIGHT; i += WATERMARK_HEIGHT) {
        for (j = 0; j < IMAGE_WIDTH; j += WATERMARK_WIDTH) {
            for (k = 0; k < WATERMARK_HEIGHT; k++) {
                watermarked_image[i][j + k] = image[i][j + k] + watermark[k][0];
            }
        }
    }
}

void extract_watermark() {
    int i, j;
    for (i = 0; i < WATERMARK_HEIGHT; i++) {
        for (j = 0; j < WATERMARK_WIDTH; j++) {
            watermark[i][j] = watermarked_image[i][j] - image[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    init_image();
    init_watermark();
    embed_watermark();
    extract_watermark();

    return 0;
}