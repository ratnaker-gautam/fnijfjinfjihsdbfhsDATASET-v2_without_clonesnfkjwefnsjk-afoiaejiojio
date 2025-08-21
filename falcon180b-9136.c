//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define W 512
#define H 512
#define M 8
#define N 8
#define P 1
#define Q 1

typedef struct {
    int x, y;
} Point;

typedef struct {
    char data[W][H];
    int watermark[W][H];
} Image;

void init(Image *img) {
    for (int i = 0; i < W; i++) {
        for (int j = 0; j < H; j++) {
            img->data[i][j] = rand() % 256;
        }
    }
}

void add_watermark(Image *img, Image *watermark) {
    for (int i = 0; i < W; i++) {
        for (int j = 0; j < H; j++) {
            if (watermark->watermark[i][j]!= 0) {
                img->data[i][j] += watermark->watermark[i][j];
            }
        }
    }
}

void print_image(Image *img) {
    for (int i = 0; i < W; i++) {
        for (int j = 0; j < H; j++) {
            printf("%d ", img->data[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Image img, watermark;

    init(&img);
    init(&watermark);

    for (int i = 0; i < W; i += M) {
        for (int j = 0; j < H; j += N) {
            watermark.watermark[i][j] = 1;
        }
    }

    add_watermark(&img, &watermark);

    print_image(&img);

    return 0;
}