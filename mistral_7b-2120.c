//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 30
#define HEIGHT 10
#define ASCII_CHARS " .:!*oe&#%@"
#define MIN(a,b) ((a)<(b)?(a):(b))
#define MAX(a,b) ((a)>(b)?(a):(b))

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} pixel_t;

void image_to_ascii(const pixel_t *image, int width, int height, char *ascii) {
    int x, y;

    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            int intensity = MAX(MIN(image[y * width + x].r, 5), 0);
            ascii[y * WIDTH + x] = ASCII_CHARS[intensity];
        }
    }
}

int main() {
    int width = WIDTH;
    int height = HEIGHT;

    pixel_t image[WIDTH * HEIGHT];

    int x, y;

    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            image[y * width + x].r = x % 15;
            image[y * width + x].g = y % 15;
            image[y * width + x].b = (x + y) % 15;
        }
    }

    char ascii[WIDTH * HEIGHT * 2];

    image_to_ascii(image, width, height, ascii);

    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            putchar(ascii[y * WIDTH + x]);
        }
        putchar('\n');
    }

    return 0;
}