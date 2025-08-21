//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

// Image data structure
typedef struct {
    unsigned char *data;
    int width;
    int height;
} Image;

// Load an image from a file
Image *load_image(const char *filename) {
    FILE *fp;
    Image *image;
    unsigned char header[54];

    // Open the file
    fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return NULL;
    }

    // Read the header
    if (fread(header, 1, 54, fp) != 54) {
        fprintf(stderr, "Error reading header from file: %s\n", filename);
        fclose(fp);
        return NULL;
    }

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: %s is not a valid BMP file\n", filename);
        fclose(fp);
        return NULL;
    }

    // Get the image dimensions
    image = malloc(sizeof(Image));
    if (!image) {
        fprintf(stderr, "Error allocating memory for image\n");
        fclose(fp);
        return NULL;
    }

    image->width = *(int *)&header[18];
    image->height = *(int *)&header[22];

    // Allocate memory for the image data
    image->data = malloc(image->width * image->height * 3);
    if (!image->data) {
        fprintf(stderr, "Error allocating memory for image data\n");
        free(image);
        fclose(fp);
        return NULL;
    }

    // Read the image data
    if (fread(image->data, 1, image->width * image->height * 3, fp) != image->width * image->height * 3) {
        fprintf(stderr, "Error reading image data from file: %s\n", filename);
        free(image->data);
        free(image);
        fclose(fp);
        return NULL;
    }

    // Close the file
    fclose(fp);

    return image;
}

// Save an image to a file
void save_image(const char *filename, Image *image) {
    FILE *fp;
    unsigned char header[54];

    // Open the file
    fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return;
    }

    // Write the header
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

    if (fwrite(header, 1, 54, fp) != 54) {
        fprintf(stderr, "Error writing header to file: %s\n", filename);
        fclose(fp);
        return;
    }

    // Write the image data
    if (fwrite(image->data, 1, image->width * image->height * 3, fp) != image->width * image->height * 3) {
        fprintf(stderr, "Error writing image data to file: %s\n", filename);
        fclose(fp);
        return;
    }

    // Close the file
    fclose(fp);
}

// Invert the colors of an image
void invert_colors(Image *image) {
    int i, j;

    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            image->data[(i * image->width + j) * 3 + 0] = 255 - image->data[(i * image->width + j) * 3 + 0];
            image->data[(i * image->width + j) * 3 + 1] = 255 - image->data[(i * image->width + j) * 3 + 1];
            image->data[(i * image->width + j) * 3 + 2] = 255 - image->data[(i * image->width + j) * 3 + 2];
        }
    }
}

// Rotate an image 90 degrees clockwise
void rotate_image(Image *image) {
    int i, j;
    unsigned char *new_data;

    // Allocate memory for the new image data
    new_data = malloc(image->width * image->height * 3);
    if (!new_data) {
        fprintf(stderr, "Error allocating memory for new image data\n");
        return;
    }

    // Rotate the image data
    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            new_data[(j * image->height + i) * 3 + 0] = image->data[(i * image->width + j) * 3 + 0];
            new_data[(j * image->height + i) * 3 + 1] = image->data[(i * image->width + j) * 3 + 1];
            new_data[(j * image->height + i) * 3 + 2] = image->data[(i * image->width + j) * 3 + 2];
        }
    }

    // Free the old image data
    free(image->data);

    // Set the new image data
    image->data = new_data;

    // Swap the width and height
    int temp = image->width;
    image->width = image->height;
    image->height = temp;
}

// Main function
int main(int argc, char **argv) {
    Image *image;

    // Check if the user specified an input file
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    // Load the image
    image = load_image(argv[1]);
    if (!image) {
        return 1;
    }

    // Invert the colors of the image
    invert_colors(image);

    // Rotate the image 90 degrees clockwise
    rotate_image(image);

    // Save the image
    save_image("output.bmp", image);

    // Free the image
    free(image->data);
    free(image);

    return 0;
}