//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned char r, g, b;
} pixel_t;

int main() {
    FILE *fp = fopen("image.bmp", "rb");
    if (!fp) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read the BMP header
    unsigned char header[54];
    if (fread(header, 1, 54, fp) != 54) {
        perror("Error reading header");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Verify that the file is a BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: File is not a BMP file\n");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Get the image dimensions
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Allocate memory for the image data
    pixel_t *image = malloc(width * height * sizeof(pixel_t));
    if (!image) {
        perror("Error allocating memory for image data");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Read the image data
    if (fread(image, 1, width * height * sizeof(pixel_t), fp) != width * height * sizeof(pixel_t)) {
        perror("Error reading image data");
        fclose(fp);
        free(image);
        return EXIT_FAILURE;
    }

    fclose(fp);

    // Flip the image vertically
    for (int i = 0; i < height / 2; i++) {
        for (int j = 0; j < width; j++) {
            pixel_t temp = image[i * width + j];
            image[i * width + j] = image[(height - i - 1) * width + j];
            image[(height - i - 1) * width + j] = temp;
        }
    }

    // Change the image brightness and contrast
    float brightness = 1.2;
    float contrast = 1.5;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            image[i * width + j].r = (unsigned char)(image[i * width + j].r * brightness * contrast);
            image[i * width + j].g = (unsigned char)(image[i * width + j].g * brightness * contrast);
            image[i * width + j].b = (unsigned char)(image[i * width + j].b * brightness * contrast);
        }
    }

    // Write the modified image to a new file
    fp = fopen("modified_image.bmp", "wb");
    if (!fp) {
        perror("Error opening file");
        free(image);
        return EXIT_FAILURE;
    }

    // Write the BMP header
    if (fwrite(header, 1, 54, fp) != 54) {
        perror("Error writing header");
        fclose(fp);
        free(image);
        return EXIT_FAILURE;
    }

    // Write the image data
    if (fwrite(image, 1, width * height * sizeof(pixel_t), fp) != width * height * sizeof(pixel_t)) {
        perror("Error writing image data");
        fclose(fp);
        free(image);
        return EXIT_FAILURE;
    }

    fclose(fp);
    free(image);

    return EXIT_SUCCESS;
}