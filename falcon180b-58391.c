//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define WIDTH 512
#define HEIGHT 512

#define NUM_WATERMARKS 3
#define WATERMARK_SIZE 64
#define WATERMARK_STRENGTH 0.5

typedef struct {
    int x, y;
    float strength;
} Watermark;

int main() {
    srand(time(NULL));

    int image[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] = rand() % 256;
        }
    }

    Watermark watermarks[NUM_WATERMARKS];
    for (int i = 0; i < NUM_WATERMARKS; i++) {
        watermarks[i].x = rand() % WIDTH;
        watermarks[i].y = rand() % HEIGHT;
        watermarks[i].strength = WATERMARK_STRENGTH;
    }

    for (int i = 0; i < NUM_WATERMARKS; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            for (int k = 0; k < WATERMARK_SIZE; k++) {
                int x = watermarks[i].x + j - WATERMARK_SIZE / 2;
                int y = watermarks[i].y + k - WATERMARK_SIZE / 2;

                if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
                    image[x][y] = (int) (image[x][y] * (1 + watermarks[i].strength));
                }
            }
        }
    }

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}