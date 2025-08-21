//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    unsigned char data[WIDTH][HEIGHT];
} image_t;

image_t image;

void init_image() {
    memset(image.data, '.', sizeof(image.data));
}

void set_pixel(int x, int y, char c) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        image.data[y][x] = c;
    }
}

char get_pixel(int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        return image.data[y][x];
    } else {
        return ' ';
    }
}

void print_image() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", image.data[y][x]);
        }
        printf("\n");
    }
}

int main() {
    init_image();

    // Draw a line from (2, 3) to (6, 7)
    for (int x = 2; x <= 6; x++) {
        set_pixel(x, 3, '*');
        set_pixel(x, 4, '*');
        set_pixel(x, 5, '*');
        set_pixel(x, 6, '*');
    }
    for (int y = 3; y <= 7; y++) {
        set_pixel(5, y, '*');
    }

    print_image();

    return 0;
}