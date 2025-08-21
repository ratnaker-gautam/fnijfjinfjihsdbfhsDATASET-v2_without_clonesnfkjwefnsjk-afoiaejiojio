//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 512
#define HEIGHT 512
#define NUM_WATERMARKS 10
#define WATERMARK_SIZE 64
#define THRESHOLD 0.5

typedef struct {
    int x, y;
} Point;

void add_watermark(int *image, int watermark) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (image[j * WIDTH + i] < THRESHOLD) {
                image[j * WIDTH + i] += watermark;
            }
        }
    }
}

int extract_watermark(int *image, int *watermarks) {
    int i, j, k;
    int num_watermarks = 0;
    for (i = 0; i < NUM_WATERMARKS; i++) {
        watermarks[i] = 0;
    }
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            for (k = 0; k < NUM_WATERMARKS; k++) {
                if (image[j * WIDTH + i] == watermarks[k]) {
                    num_watermarks++;
                    break;
                }
            }
        }
    }
    return num_watermarks;
}

void generate_watermarks(int *watermarks) {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_WATERMARKS; i++) {
        watermarks[i] = rand() % 256;
    }
}

int main() {
    int image[WIDTH * HEIGHT];
    int watermarks[NUM_WATERMARKS];
    Point points[NUM_WATERMARKS];
    int i, j, k;
    int num_watermarks;

    generate_watermarks(watermarks);

    for (i = 0; i < NUM_WATERMARKS; i++) {
        points[i].x = rand() % WIDTH;
        points[i].y = rand() % HEIGHT;
        add_watermark(image, watermarks[i]);
    }

    num_watermarks = extract_watermark(image, watermarks);

    printf("Number of watermarks extracted: %d\n", num_watermarks);

    return 0;
}