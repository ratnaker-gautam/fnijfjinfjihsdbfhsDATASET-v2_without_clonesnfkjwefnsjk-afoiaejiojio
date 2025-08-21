//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the image struct
typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

// Load an image from a file
Image *load_image(const char *filename) {
    // Open the file
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return NULL;
    }

    // Read the header
    unsigned char header[54];
    if (fread(header, 54, 1, fp) != 1) {
        fprintf(stderr, "Error reading header from file %s\n", filename);
        fclose(fp);
        return NULL;
    }

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: file %s is not a valid BMP file\n", filename);
        fclose(fp);
        return NULL;
    }

    // Get the image width and height
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Allocate memory for the image data
    unsigned char *data = (unsigned char *)malloc(width * height * 3);
    if (data == NULL) {
        fprintf(stderr, "Error allocating memory for image data\n");
        fclose(fp);
        return NULL;
    }

    // Read the image data
    if (fread(data, width * height * 3, 1, fp) != 1) {
        fprintf(stderr, "Error reading image data from file %s\n", filename);
        fclose(fp);
        free(data);
        return NULL;
    }

    // Close the file
    fclose(fp);

    // Create the image struct
    Image *image = (Image *)malloc(sizeof(Image));
    if (image == NULL) {
        fprintf(stderr, "Error allocating memory for image struct\n");
        free(data);
        return NULL;
    }

    image->width = width;
    image->height = height;
    image->data = data;

    return image;
}

// Save an image to a file
int save_image(const Image *image, const char *filename) {
    // Open the file
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return -1;
    }

    // Write the header
    unsigned char header[54];
    header[0] = 'B';
    header[1] = 'M';
    *(int *)&header[2] = 54 + image->width * image->height * 3;
    *(int *)&header[10] = 54;
    *(int *)&header[14] = 40;
    *(int *)&header[18] = image->width;
    *(int *)&header[22] = image->height;
    *(short *)&header[26] = 1;
    *(short *)&header[28] = 24;
    *(int *)&header[30] = 0;
    *(int *)&header[34] = image->width * image->height * 3;
    *(int *)&header[38] = 0;
    *(int *)&header[42] = 0;
    *(int *)&header[46] = 0;
    *(int *)&header[50] = 0;
    if (fwrite(header, 54, 1, fp) != 1) {
        fprintf(stderr, "Error writing header to file %s\n", filename);
        fclose(fp);
        return -1;
    }

    // Write the image data
    if (fwrite(image->data, image->width * image->height * 3, 1, fp) != 1) {
        fprintf(stderr, "Error writing image data to file %s\n", filename);
        fclose(fp);
        return -1;
    }

    // Close the file
    fclose(fp);

    return 0;
}

// Invert the colors of an image
void invert_image(Image *image) {
    for (int i = 0; i < image->width * image->height * 3; i++) {
        image->data[i] = 255 - image->data[i];
    }
}

// Main function
int main(int argc, char **argv) {
    // Check if the user specified an input image file
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input image file>\n", argv[0]);
        return 1;
    }

    // Load the input image
    Image *image = load_image(argv[1]);
    if (image == NULL) {
        return 1;
    }

    // Invert the colors of the image
    invert_image(image);

    // Save the output image
    if (save_image(image, "output.bmp") != 0) {
        return 1;
    }

    // Free the image memory
    free(image->data);
    free(image);

    return 0;
}