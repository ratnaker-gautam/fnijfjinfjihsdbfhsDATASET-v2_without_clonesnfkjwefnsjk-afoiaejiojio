//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 1000
#define MAX_HEIGHT 1000

typedef struct {
    int width;
    int height;
    char data[MAX_WIDTH * MAX_HEIGHT];
} Image;

void create_image(Image* img, int width, int height) {
    img->width = width;
    img->height = height;
    memset(img->data, 0, width * height);
}

void set_pixel(Image* img, int x, int y, char value) {
    if (x >= 0 && x < img->width && y >= 0 && y < img->height) {
        img->data[y * img->width + x] = value;
    }
}

char get_pixel(Image* img, int x, int y) {
    if (x >= 0 && x < img->width && y >= 0 && y < img->height) {
        return img->data[y * img->width + x];
    } else {
        return 0;
    }
}

void print_image(Image* img) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            printf("%c", get_pixel(img, x, y));
        }
        printf("\n");
    }
}

int main() {
    Image img;
    create_image(&img, 10, 10);

    set_pixel(&img, 0, 0, 'X');
    set_pixel(&img, 9, 9, 'O');

    print_image(&img);

    return 0;
}