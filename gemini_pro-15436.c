//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 1024

typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} pixel;

int main() {
    // Get the image size
    int width, height;
    printf("Enter the width of the image: ");
    scanf("%d", &width);
    printf("Enter the height of the image: ");
    scanf("%d", &height);

    // Allocate memory for the image
    pixel *image = malloc(width * height * sizeof(pixel));
    if (image == NULL) {
        printf("Error allocating memory for the image.\n");
        return 1;
    }

    // Read the image data from a file
    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error opening the image file.\n");
        free(image);
        return 1;
    }

    fread(image, sizeof(pixel), width * height, fp);
    fclose(fp);

    // Flip the image vertically
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height / 2; j++) {
            pixel temp = image[i * height + j];
            image[i * height + j] = image[i * height + height - j - 1];
            image[i * height + height - j - 1] = temp;
        }
    }

    // Change the brightness and contrast of the image
    float brightness, contrast;
    printf("Enter the brightness value (0-255): ");
    scanf("%f", &brightness);
    printf("Enter the contrast value (0-1): ");
    scanf("%f", &contrast);

    for (int i = 0; i < width * height; i++) {
        // Adjust the brightness
        image[i].red = (unsigned char) (image[i].red + brightness);
        image[i].green = (unsigned char) (image[i].green + brightness);
        image[i].blue = (unsigned char) (image[i].blue + brightness);

        // Adjust the contrast
        image[i].red = (unsigned char) (255 * pow(image[i].red / 255.0, contrast));
        image[i].green = (unsigned char) (255 * pow(image[i].green / 255.0, contrast));
        image[i].blue = (unsigned char) (255 * pow(image[i].blue / 255.0, contrast));
    }

    // Write the modified image to a file
    fp = fopen("modified_image.bmp", "wb");
    if (fp == NULL) {
        printf("Error opening the modified image file.\n");
        free(image);
        return 1;
    }

    fwrite(image, sizeof(pixel), width * height, fp);
    fclose(fp);

    // Free the memory allocated for the image
    free(image);

    return 0;
}