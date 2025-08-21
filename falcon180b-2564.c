//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_WIDTH 1000
#define MAX_HEIGHT 1000

typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

Image *createImage(int width, int height) {
    Image *image = (Image *)malloc(sizeof(Image));
    if (image == NULL) {
        printf("Error creating image\n");
        exit(1);
    }
    image->width = width;
    image->height = height;
    image->data = (unsigned char *)malloc(width * height * 3);
    if (image->data == NULL) {
        printf("Error allocating image data\n");
        exit(1);
    }
    memset(image->data, 0, width * height * 3);
    return image;
}

void destroyImage(Image *image) {
    free(image->data);
    free(image);
}

void flipImage(Image *image) {
    int width = image->width;
    int height = image->height;
    unsigned char *data = image->data;

    for (int y = 0; y < height / 2; y++) {
        for (int x = 0; x < width; x++) {
            int index1 = y * width + x;
            int index2 = (height - y - 1) * width + x;
            unsigned char temp = data[index1];
            data[index1] = data[index2];
            data[index2] = temp;
        }
    }
}

void changeBrightness(Image *image, int delta) {
    int width = image->width;
    int height = image->height;
    unsigned char *data = image->data;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int index = y * width + x;
            int value = data[index];

            value += delta;
            if (value > 255) {
                value = 255;
            } else if (value < 0) {
                value = 0;
            }

            data[index] = value;
        }
    }
}

void changeContrast(Image *image, float factor) {
    int width = image->width;
    int height = image->height;
    unsigned char *data = image->data;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int index = y * width + x;
            int value = data[index];

            value = (int)(factor * value + 0.5);

            if (value > 255) {
                value = 255;
            } else if (value < 0) {
                value = 0;
            }

            data[index] = value;
        }
    }
}

int main() {
    Image *image = createImage(640, 480);

    flipImage(image);
    changeBrightness(image, 50);
    changeContrast(image, 1.5);

    destroyImage(image);

    return 0;
}