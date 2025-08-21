//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_PIXELS (WIDTH * HEIGHT)

typedef struct {
    int x, y;
    int r, g, b;
} Pixel;

int main() {
    srand(time(NULL));

    Pixel *pixels = malloc(MAX_PIXELS * sizeof(Pixel));
    if (pixels == NULL) {
        printf("Error: Failed to allocate memory for pixels.\n");
        return 1;
    }

    for (int i = 0; i < MAX_PIXELS; ++i) {
        pixels[i].x = rand() % WIDTH;
        pixels[i].y = rand() % HEIGHT;
        pixels[i].r = rand() % 256;
        pixels[i].g = rand() % 256;
        pixels[i].b = rand() % 256;
    }

    printf("P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            int index = y * WIDTH + x;

            if (index >= MAX_PIXELS) {
                break;
            }

            Pixel pixel = pixels[index];

            printf("%d %d %d ", pixel.r, pixel.g, pixel.b);
        }
        printf("\n");
    }

    free(pixels);
    return 0;
}