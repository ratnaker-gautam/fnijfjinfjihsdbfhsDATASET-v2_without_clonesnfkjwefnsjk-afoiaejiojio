//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define IMAGE_SIZE 512
#define NUM_WATERMARKS 3

typedef struct {
    int x;
    int y;
    int intensity;
} Watermark;

void generate_watermarks(Watermark *watermarks) {
    for (int i = 0; i < NUM_WATERMARKS; i++) {
        watermarks[i].x = rand() % IMAGE_SIZE;
        watermarks[i].y = rand() % IMAGE_SIZE;
        watermarks[i].intensity = rand() % 256;
    }
}

void embed_watermarks(int *image, Watermark *watermarks) {
    for (int i = 0; i < NUM_WATERMARKS; i++) {
        int x = watermarks[i].x;
        int y = watermarks[i].y;
        int intensity = watermarks[i].intensity;
        int offset = (y * IMAGE_SIZE) + x;
        image[offset] += intensity;
    }
}

void detect_watermarks(int *image, Watermark *watermarks) {
    for (int i = 0; i < NUM_WATERMARKS; i++) {
        int x = watermarks[i].x;
        int y = watermarks[i].y;
        int intensity = watermarks[i].intensity;
        int offset = (y * IMAGE_SIZE) + x;
        if (image[offset] == intensity) {
            printf("Watermark %d detected at (%d, %d)\n", i + 1, x, y);
        }
    }
}

int main() {
    srand(time(NULL));
    Watermark watermarks[NUM_WATERMARKS];
    generate_watermarks(watermarks);
    int image[IMAGE_SIZE * IMAGE_SIZE];
    for (int i = 0; i < IMAGE_SIZE * IMAGE_SIZE; i++) {
        image[i] = rand() % 256;
    }
    embed_watermarks(image, watermarks);
    printf("Embedded watermarks:\n");
    for (int i = 0; i < NUM_WATERMARKS; i++) {
        printf("Watermark %d at (%d, %d) with intensity %d\n", i + 1, watermarks[i].x, watermarks[i].y, watermarks[i].intensity);
    }
    detect_watermarks(image, watermarks);
    return 0;
}