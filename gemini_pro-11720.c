//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    unsigned char r, g, b;
} rgb;

int main() {
    FILE *fp = fopen("image.bmp", "rb");
    if (!fp) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Read the BMP header
    unsigned char header[54];
    if (fread(header, sizeof(header), 1, fp) != 1) {
        perror("fread");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Invalid BMP file\n");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Get the image dimensions
    unsigned int width = *(unsigned int *)&header[18];
    unsigned int height = *(unsigned int *)&header[22];

    // Read the image data
    unsigned char *data = malloc(width * height * 3);
    if (!data) {
        perror("malloc");
        fclose(fp);
        return EXIT_FAILURE;
    }
    if (fread(data, width * height * 3, 1, fp) != 1) {
        perror("fread");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Flip the image horizontally
    for (unsigned int i = 0; i < height; i++) {
        for (unsigned int j = 0; j < width / 2; j++) {
            unsigned char temp = data[i * width * 3 + j * 3];
            data[i * width * 3 + j * 3] = data[i * width * 3 + (width - j - 1) * 3];
            data[i * width * 3 + (width - j - 1) * 3] = temp;
        }
    }

    // Change the brightness and contrast
    float brightness = 0.5;
    float contrast = 1.5;
    for (unsigned int i = 0; i < height; i++) {
        for (unsigned int j = 0; j < width; j++) {
            data[i * width * 3 + j * 3] = (unsigned char)roundf((float)data[i * width * 3 + j * 3] * brightness * contrast);
            data[i * width * 3 + j * 3 + 1] = (unsigned char)roundf((float)data[i * width * 3 + j * 3 + 1] * brightness * contrast);
            data[i * width * 3 + j * 3 + 2] = (unsigned char)roundf((float)data[i * width * 3 + j * 3 + 2] * brightness * contrast);
        }
    }

    // Write the modified image data to a new file
    FILE *fp2 = fopen("image_modified.bmp", "wb");
    if (!fp2) {
        perror("fopen");
        fclose(fp);
        free(data);
        return EXIT_FAILURE;
    }
    if (fwrite(header, sizeof(header), 1, fp2) != 1) {
        perror("fwrite");
        fclose(fp);
        fclose(fp2);
        free(data);
        return EXIT_FAILURE;
    }
    if (fwrite(data, width * height * 3, 1, fp2) != 1) {
        perror("fwrite");
        fclose(fp);
        fclose(fp2);
        free(data);
        return EXIT_FAILURE;
    }

    fclose(fp);
    fclose(fp2);
    free(data);

    return EXIT_SUCCESS;
}