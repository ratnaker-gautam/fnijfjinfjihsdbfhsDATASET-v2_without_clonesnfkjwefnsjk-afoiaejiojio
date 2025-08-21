//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024
#define MAX_PIXELS (MAX_WIDTH * MAX_HEIGHT)

typedef struct {
    int width;
    int height;
    int *pixels;
} Image;

void generateRandomImage(Image *image) {
    srand(time(NULL));

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            image->pixels[y * image->width + x] = rand() % 256;
        }
    }
}

void printImage(const Image *image) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            printf("%d ", image->pixels[y * image->width + x]);
        }
        printf("\n");
    }
}

int main() {
    Image image;

    if (MAX_PIXELS <= 0) {
        printf("Error: Invalid image size.\n");
        return 1;
    }

    image.width = MAX_WIDTH;
    image.height = MAX_HEIGHT;
    image.pixels = malloc(MAX_PIXELS * sizeof(int));

    if (image.pixels == NULL) {
        printf("Error: Unable to allocate memory.\n");
        return 1;
    }

    generateRandomImage(&image);

    printImage(&image);

    free(image.pixels);

    return 0;
}