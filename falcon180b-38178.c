//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_PIXELS 10000
#define PIXEL_SIZE 5

int main(void) {
    srand(time(NULL));
    int pixels[MAX_PIXELS];
    int num_pixels = 0;

    for (int i = 0; i < MAX_PIXELS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (num_pixels >= MAX_PIXELS - 100) {
            int j;
            for (j = 0; j < num_pixels; j++) {
                int d = sqrt(pow(pixels[j] - x, 2) + pow(pixels[j] - y, 2));
                if (d < PIXEL_SIZE) {
                    break;
                }
            }
            if (j == num_pixels) {
                pixels[num_pixels++] = x;
                pixels[num_pixels++] = y;
            }
        } else {
            pixels[num_pixels++] = x;
            pixels[num_pixels++] = y;
        }
    }

    printf("P6\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int d = sqrt(pow(x - pixels[0], 2) + pow(y - pixels[1], 2));
            if (d < PIXEL_SIZE) {
                printf("%d %d %d\n", 0, 0, 0);
            } else {
                printf("%d %d %d\n", 255, 255, 255);
            }
        }
    }

    return 0;
}