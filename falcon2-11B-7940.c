//Falcon2-11B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_IMAGE_SIZE 1000

typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

void create_image(Image *image, int width, int height) {
    image->width = width;
    image->height = height;
    image->data = (unsigned char *) malloc(width * height * sizeof(unsigned char));
    memset(image->data, 0, width * height * sizeof(unsigned char));
}

void flip_image(Image *image) {
    int i, j;
    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width / 2; j++) {
            unsigned char temp = image->data[i * image->width + j];
            image->data[i * image->width + j] = image->data[i * image->width + image->width - j - 1];
            image->data[i * image->width + image->width - j - 1] = temp;
        }
    }
}

void change_brightness_contrast(Image *image, float brightness, float contrast) {
    int i, j;
    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            unsigned char pixel = image->data[i * image->width + j];
            unsigned char new_pixel = (unsigned char) (pixel * contrast + (255 - pixel) * brightness);
            image->data[i * image->width + j] = new_pixel;
        }
    }
}

int main() {
    Image image;
    create_image(&image, 1000, 1000);

    // Flip the image horizontally
    flip_image(&image);

    // Change the brightness and contrast
    float brightness = 1.5;
    float contrast = 1.2;
    change_brightness_contrast(&image, brightness, contrast);

    // Display the image
    printf("Flipped Image:n");
    for (int i = 0; i < image.height; i++) {
        for (int j = 0; j < image.width; j++) {
            printf("%d ", image.data[i * image.width + j]);
        }
        printf("\n");
    }

    return 0;
}