//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    int width;
    int height;
    char data[MAX_SIZE];
} Image;

void create_image(Image *img, int width, int height) {
    img->width = width;
    img->height = height;
    memset(img->data, 0, MAX_SIZE);
}

void draw_pixel(Image *img, int x, int y, int color) {
    int index = (y * img->width + x) * 3;
    img->data[index] = color;
    img->data[index + 1] = color;
    img->data[index + 2] = color;
}

void save_image(Image *img, char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: Failed to save image.\n");
        exit(1);
    }

    fwrite(img->data, 1, MAX_SIZE, fp);
    fclose(fp);
}

int main() {
    Image img;
    create_image(&img, 500, 500);

    int x = 0, y = 0;
    int color = 0xff0000; // Red

    for (int i = 0; i < img.height; i++) {
        for (int j = 0; j < img.width; j++) {
            draw_pixel(&img, j, i, color);

            if (i == 0 || i == img.height - 1 || j == 0 || j == img.width - 1) {
                color = 0xffffff; // White
            } else {
                color = 0x0000ff; // Blue
            }
        }
    }

    save_image(&img, "image.bin");

    return 0;
}