//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define WIDTH 256
#define HEIGHT 256
#define MAX_PIXEL_VALUE 255

#define NUM_WATERMARKS 3
#define WATERMARK_SIZE 64

typedef struct {
    char message[64];
    int x, y;
    int strength;
} Watermark;

Watermark watermarks[NUM_WATERMARKS] = {
    {"Watermark 1", 50, 50, 50},
    {"Watermark 2", 100, 100, 50},
    {"Watermark 3", 150, 150, 50}
};

void generateWatermark(int x, int y, char* message, int strength) {
    int i, j;
    for (i = 0; i < WATERMARK_SIZE; i++) {
        for (j = 0; j < WATERMARK_SIZE; j++) {
            int value = (int)round(strength * pow(cos(i * 3.14159 / WATERMARK_SIZE), 2) + cos(j * 3.14159 / WATERMARK_SIZE));
            if (value > MAX_PIXEL_VALUE) {
                value = MAX_PIXEL_VALUE;
            }
            printf("%c%d ", message[i * 8 + j], value);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int i, j;
    for (i = 0; i < NUM_WATERMARKS; i++) {
        watermarks[i].strength = rand() % 101;
    }
    int image[WIDTH * HEIGHT];
    memset(image, 0, WIDTH * HEIGHT);
    for (i = 0; i < NUM_WATERMARKS; i++) {
        generateWatermark(watermarks[i].x, watermarks[i].y, watermarks[i].message, watermarks[i].strength);
    }
    int watermarkIndex = 0;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int k = 0;
            while (k < NUM_WATERMARKS && watermarks[k].x > i + WATERMARK_SIZE || watermarks[k].y > j + WATERMARK_SIZE) {
                k++;
            }
            if (k < NUM_WATERMARKS) {
                int xOffset = i - watermarks[k].x;
                int yOffset = j - watermarks[k].y;
                int watermarkX = xOffset % WATERMARK_SIZE;
                int watermarkY = yOffset % WATERMARK_SIZE;
                image[j * WIDTH + i] = watermarks[k].strength * watermarks[watermarkIndex].message[watermarkY * 8 + watermarkX] + (1 - watermarks[k].strength) * image[j * WIDTH + i];
            }
        }
    }
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d ", image[j * WIDTH + i]);
        }
        printf("\n");
    }
    return 0;
}