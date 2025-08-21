//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512

int main() {
    int *image = (int *) malloc(WIDTH * HEIGHT * sizeof(int));
    if (image == NULL) {
        printf("Error allocating memory!\n");
        return 1;
    }

    // Initialize the image with random values
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        image[i] = rand() % 256;
    }

    // Flip the image horizontally
    for (int i = 0; i < WIDTH * HEIGHT / 2; i++) {
        int temp = image[i];
        image[i] = image[WIDTH * HEIGHT - i - 1];
        image[WIDTH * HEIGHT - i - 1] = temp;
    }

    // Change the brightness and contrast of the image
    int brightness = 50;
    int contrast = 20;
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        int value = image[i];
        value += brightness;
        value = (value * contrast) / 100;
        if (value < 0) {
            value = 0;
        } else if (value > 255) {
            value = 255;
        }
        image[i] = value;
    }

    // Save the modified image to a file
    FILE *outfile = fopen("modified_image.png", "wb");
    if (outfile == NULL) {
        printf("Error opening output file!\n");
        return 1;
    }

    fwrite(image, sizeof(int), WIDTH * HEIGHT, outfile);
    fclose(outfile);

    free(image);
    return 0;
}