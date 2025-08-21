//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define THRESHOLD 0.5
#define MAX_ITER 100

int image[WIDTH][HEIGHT];

void generate_image() {
    for (int i = 0; i < WIDTH; ++i) {
        for (int j = 0; j < HEIGHT; ++j) {
            image[i][j] = rand() % 256;
        }
    }
}

void add_watermark(int watermark[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; ++i) {
        for (int j = 0; j < HEIGHT; ++j) {
            if (watermark[i][j] == 1) {
                image[i][j] = 255;
            }
        }
    }
}

void save_image(const char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Cannot create file: %s\n", filename);
        exit(1);
    }

    for (int i = 0; i < WIDTH; ++i) {
        for (int j = 0; j < HEIGHT; ++j) {
            fprintf(fp, "%d ", image[i][j]);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}

int main() {
    srand(time(NULL));
    generate_image();

    int watermark[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; ++i) {
        for (int j = 0; j < HEIGHT; ++j) {
            if (rand() % 2 == 0) {
                watermark[i][j] = 1;
            }
        }
    }

    add_watermark(watermark);

    save_image("watermarked.txt");

    return 0;
}