//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define W 512
#define H 512
#define B 8 //bits per pixel
#define M 4 //bits per pixel
#define N 8 //bits per pixel
#define P 4 //bits per pixel

typedef struct {
    int x, y;
} Point;

typedef enum {
    RED = 0,
    GREEN = 1,
    BLUE = 2,
    ALPHA = 3
} Channel;

typedef struct {
    int value;
    Channel channel;
} Pixel;

void init(Pixel image[W][H]) {
    for (int i = 0; i < W; i++) {
        for (int j = 0; j < H; j++) {
            image[i][j].value = rand() % 256;
            image[i][j].channel = rand() % 4;
        }
    }
}

void print(Pixel image[W][H]) {
    for (int i = 0; i < W; i++) {
        for (int j = 0; j < H; j++) {
            printf("%d ", image[i][j].value);
        }
        printf("\n");
    }
}

void addWatermark(Pixel image[W][H], Pixel watermark[W][H]) {
    for (int i = 0; i < W; i++) {
        for (int j = 0; j < H; j++) {
            int value = (image[i][j].value + watermark[i][j].value) / 2;
            image[i][j].value = value;
        }
    }
}

void detectWatermark(Pixel image[W][H], Pixel watermark[W][H]) {
    for (int i = 0; i < W; i++) {
        for (int j = 0; j < H; j++) {
            if (image[i][j].value!= watermark[i][j].value) {
                printf("Watermark detected at (%d, %d)\n", i, j);
            }
        }
    }
}

int main() {
    Pixel image[W][H];
    Pixel watermark[W][H];

    init(image);
    init(watermark);

    addWatermark(image, watermark);

    print(image);

    detectWatermark(image, watermark);

    return 0;
}