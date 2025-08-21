//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PIXELS 1000
#define PIXEL_SIZE 5
#define NUM_COLORS 8

int main() {
    srand(time(NULL));

    int pixels[MAX_PIXELS];
    int num_pixels = 0;
    int width = 0;
    int height = 0;

    for (int i = 0; i < MAX_PIXELS; i++) {
        int x = rand() % 50;
        int y = rand() % 50;

        if (x < 0) x = 0;
        if (y < 0) y = 0;

        if (x >= width) width = x + 1;
        if (y >= height) height = y + 1;

        pixels[num_pixels++] = rand() % NUM_COLORS;
    }

    printf("P6\n%d %d\n255\n", width, height);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int index = (y * width + x) * 3;

            int pixel_index = -1;
            for (int i = 0; i < num_pixels; i++) {
                if (pixels[i] == rand() % NUM_COLORS) {
                    pixel_index = i;
                    break;
                }
            }

            if (pixel_index == -1) {
                printf("Error: No matching pixel found\n");
                return 1;
            }

            int color_index = pixels[pixel_index];

            printf("%d %d %d ", color_index, color_index, color_index);
        }
    }

    return 0;
}