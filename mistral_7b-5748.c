//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 32
#define HEIGHT 32

typedef struct {
    unsigned char r, g, b;
} pixel_t;

char* image_to_ascii(pixel_t image[WIDTH][HEIGHT]) {
    char *ascii = malloc(sizeof(char) * (WIDTH * HEIGHT + 3 * (WIDTH * HEIGHT + 1)));
    int i, j, r, g, b, index;

    strcpy(ascii, "\033[1;1H\033[J"); // Clear the console

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            r = image[i][j].r;
            g = image[i][j].g;
            b = image[i][j].b;

            index = (r > g && r > b) ? ((r > 128) ? 'R' - 64 : r) :
                   (g > b) ? ((g > 128) ? 'G' - 64 : g) : ((b > 128) ? 'B' - 64 : b);

            ascii[i * WIDTH * 3 + j * 3] = index;
            ascii[i * WIDTH * 3 + j * 3 + 1] = ' ';
            ascii[i * WIDTH * 3 + j * 3 + 2] = index > 31 && index < 95 ? index : '?';
        }
        ascii[i * WIDTH * 3 + WIDTH * 3 + j] = '\n';
    }

    return ascii;
}

int main() {
    int i, j;
    pixel_t image[WIDTH][HEIGHT];

    // Initialize the image with some medieval pattern
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if ((i < 4 || i > HEIGHT - 4) || (j < 4 || j > WIDTH - 4)) {
                image[i][j] = (pixel_t){ 255, 0, 0 };
            } else if (i % 2 == 0 || j % 2 == 0) {
                image[i][j] = (pixel_t){ 0, 255, 0 };
            } else {
                image[i][j] = (pixel_t){ 0, 0, 255 };
            }
        }
    }

    char *ascii = image_to_ascii(image);
    puts(ascii);

    free(ascii);

    return 0;
}