//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    int width;
    int height;
    char *data;
} Image;

void create_image(Image *img, int width, int height) {
    img->width = width;
    img->height = height;
    img->data = (char *)malloc(width * height * sizeof(char));
    if (img->data == NULL) {
        printf("Error: Failed to allocate memory for image data.\n");
        exit(1);
    }
    memset(img->data, 0, width * height * sizeof(char));
}

void destroy_image(Image *img) {
    free(img->data);
}

void draw_pixel(Image *img, int x, int y, char color) {
    if (x >= 0 && x < img->width && y >= 0 && y < img->height) {
        img->data[y * img->width + x] = color;
    }
}

void fill_rectangle(Image *img, int x1, int y1, int x2, int y2, char color) {
    for (int i = x1; i <= x2; i++) {
        for (int j = y1; j <= y2; j++) {
            draw_pixel(img, i, j, color);
        }
    }
}

void save_image(Image *img, char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: Failed to open file for writing.\n");
        exit(1);
    }
    fwrite(img->data, img->width * img->height, sizeof(char), fp);
    fclose(fp);
}

void main() {
    Image img;
    create_image(&img, 500, 500);

    fill_rectangle(&img, 0, 0, 499, 499, '#');

    save_image(&img, "image.bmp");

    destroy_image(&img);
}