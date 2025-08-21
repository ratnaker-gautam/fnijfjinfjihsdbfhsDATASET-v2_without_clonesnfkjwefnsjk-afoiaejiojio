//Falcon2-11B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX_IMAGE_SIZE 512

typedef struct {
    int width;
    int height;
    unsigned char* data;
} Image;

void flip_horizontally(Image* image) {
    int i, j;
    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            image->data[j + i * image->width] = image->data[image->width - j - 1 + i * image->width];
        }
    }
}

void flip_vertically(Image* image) {
    int i, j;
    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            image->data[j + i * image->width] = image->data[i * image->width + j];
        }
    }
}

void change_brightness(Image* image, float factor) {
    int i, j;
    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            image->data[j + i * image->width] = image->data[j + i * image->width] * (1 - factor) + image->data[j + i * image->width] * factor;
        }
    }
}

void change_contrast(Image* image, float factor) {
    int i, j;
    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            image->data[j + i * image->width] = (image->data[j + i * image->width] - 128) * factor + 128;
        }
    }
}

void save_image(const char* filename, Image* image) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        return;
    }
    fwrite(image->data, image->width, image->height, file);
    fclose(file);
}

int main() {
    Image input_image;
    input_image.width = MAX_IMAGE_SIZE;
    input_image.height = MAX_IMAGE_SIZE;
    input_image.data = (unsigned char*)malloc(input_image.width * input_image.height);
    if (input_image.data == NULL) {
        printf("Error allocating memory for image data.\n");
        return 1;
    }

    srand(time(NULL));

    for (int i = 0; i < input_image.height; i++) {
        for (int j = 0; j < input_image.width; j++) {
            input_image.data[j + i * input_image.width] = (unsigned char)(rand() % 256);
        }
    }

    Image output_image;
    output_image.width = input_image.width;
    output_image.height = input_image.height;
    output_image.data = (unsigned char*)malloc(output_image.width * output_image.height);
    if (output_image.data == NULL) {
        printf("Error allocating memory for output image data.\n");
        return 1;
    }

    flip_horizontally(&input_image);
    change_brightness(&input_image, 0.5);
    save_image("output.png", &output_image);

    return 0;
}