//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 30
#define HEIGHT 10
#define MAX_CHAR 94 // number of printable ASCII characters

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} pixel;

void rgb_to_grayscale(pixel color) {
    unsigned char intensity;
    intensity = (3.f * color.r + 5.f * color.g + color.b) / 8.f;
    color.r = intensity;
    color.g = intensity;
    color.b = intensity;
}

void image_to_ascii(pixel image[WIDTH][HEIGHT]) {
    char ascii_art[WIDTH][HEIGHT][MAX_CHAR + 1];
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            rgb_to_grayscale(image[j][i]);
            ascii_art[j][i][image[j][i].r / 3] = '*';
            ascii_art[j][i][image[j][i].g / 3] = 'o';
            ascii_art[j][i][image[j][i].b / 3] = '.' ;
            ascii_art[j][i][MAX_CHAR] = '\0';
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH - 1; j++) {
            printf("%s\n", ascii_art[j][i]);
        }
        printf("%s\n", ascii_art[WIDTH - 1][i]);
    }
}

int main() {
    pixel image[WIDTH][HEIGHT];
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            image[j][i].r = j < WIDTH / 2 ? j + 10 : 255 - j;
            image[j][i].g = i < HEIGHT / 2 ? i + 10 : 255 - i;
            image[j][i].b = (j + i) % 2 ? 0 : 255;
        }
    }

    image_to_ascii(image);

    return 0;
}