//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define WATERMARK_SIZE 1024
#define IMAGE_WIDTH 256
#define IMAGE_HEIGHT 256
#define NUM_WATERMARKS 10

typedef struct {
    int x, y;
    int strength;
} Watermark;

void generateWatermark(Watermark *watermark, int seed) {
    srand(seed);
    watermark->x = rand() % IMAGE_WIDTH;
    watermark->y = rand() % IMAGE_HEIGHT;
    watermark->strength = rand() % 100;
}

void applyWatermark(int *image, Watermark *watermark) {
    int x = watermark->x;
    int y = watermark->y;
    int strength = watermark->strength;
    int offset = y * IMAGE_WIDTH + x;

    for (int i = 0; i < WATERMARK_SIZE; i++) {
        int index = offset + i;
        int value = image[index];

        if (value > 128) {
            value += strength;
        } else {
            value -= strength;
        }

        image[index] = value;
    }
}

void embedWatermarks(int *image, Watermark *watermarks, int numWatermarks) {
    for (int i = 0; i < numWatermarks; i++) {
        Watermark watermark;
        generateWatermark(&watermark, i);
        applyWatermark(image, &watermark);
    }
}

int main() {
    int image[IMAGE_WIDTH * IMAGE_HEIGHT];
    Watermark watermarks[NUM_WATERMARKS];

    srand(time(NULL));

    for (int i = 0; i < IMAGE_WIDTH * IMAGE_HEIGHT; i++) {
        image[i] = rand() % 256;
    }

    for (int i = 0; i < NUM_WATERMARKS; i++) {
        Watermark watermark;
        generateWatermark(&watermark, i);
        applyWatermark(image, &watermark);
    }

    printf("Watermarked image:\n");
    for (int i = 0; i < IMAGE_WIDTH * IMAGE_HEIGHT; i++) {
        printf("%d ", image[i]);
    }

    return 0;
}