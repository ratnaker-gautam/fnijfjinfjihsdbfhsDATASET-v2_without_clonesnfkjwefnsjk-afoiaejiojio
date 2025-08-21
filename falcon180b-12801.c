//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int width;
    int height;
    char *data;
} Image;

Image createImage(int width, int height) {
    Image img = {0};
    img.width = width;
    img.height = height;
    img.data = malloc(width * height * sizeof(char));
    if (img.data == NULL) {
        printf("Error: Failed to allocate memory for image.\n");
        exit(1);
    }
    return img;
}

void destroyImage(Image *img) {
    free(img->data);
}

void setPixel(Image *img, int x, int y, char color) {
    int index = y * img->width + x;
    img->data[index] = color;
}

char getPixel(Image *img, int x, int y) {
    int index = y * img->width + x;
    return img->data[index];
}

void printImage(Image img) {
    for (int y = 0; y < img.height; y++) {
        for (int x = 0; x < img.width; x++) {
            char c = getPixel(&img, x, y);
            printf("%c", c);
        }
        printf("\n");
    }
}

int main() {
    Image img = createImage(10, 10);
    setPixel(&img, 0, 0, 'X');
    setPixel(&img, 9, 9, 'X');
    printImage(img);
    destroyImage(&img);
    return 0;
}