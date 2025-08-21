//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Image structure
typedef struct {
    int width;
    int height;
    int channels;
    unsigned char *data;
} Image;

// Load an image from a file
Image *load_image(const char *filename) {
    // Open the file
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Error: could not open file '%s'.\n", filename);
        return NULL;
    }

    // Read the header
    unsigned char header[54];
    if (fread(header, 1, 54, file) != 54) {
        printf("Error: could not read header from file '%s'.\n", filename);
        fclose(file);
        return NULL;
    }

    // Check if the file is a BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        printf("Error: file '%s' is not a BMP file.\n", filename);
        fclose(file);
        return NULL;
    }

    // Get the image dimensions and channels
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];
    int channels = 3;

    // Allocate memory for the image data
    unsigned char *data = malloc(width * height * channels);
    if (!data) {
        printf("Error: could not allocate memory for image data.\n");
        fclose(file);
        return NULL;
    }

    // Read the image data
    if (fread(data, 1, width * height * channels, file) != width * height * channels) {
        printf("Error: could not read image data from file '%s'.\n", filename);
        fclose(file);
        free(data);
        return NULL;
    }

    // Close the file
    fclose(file);

    // Return the image
    Image *image = malloc(sizeof(Image));
    image->width = width;
    image->height = height;
    image->channels = channels;
    image->data = data;
    return image;
}

// Save an image to a file
void save_image(const Image *image, const char *filename) {
    // Open the file
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Error: could not open file '%s'.\n", filename);
        return;
    }

    // Write the header
    unsigned char header[54];
    memset(header, 0, 54);
    header[0] = 'B';
    header[1] = 'M';
    *(int *)&header[18] = image->width;
    *(int *)&header[22] = image->height;
    *(int *)&header[28] = 24;
    if (fwrite(header, 1, 54, file) != 54) {
        printf("Error: could not write header to file '%s'.\n", filename);
        fclose(file);
        return;
    }

    // Write the image data
    if (fwrite(image->data, 1, image->width * image->height * image->channels, file) != image->width * image->height * image->channels) {
        printf("Error: could not write image data to file '%s'.\n", filename);
        fclose(file);
        return;
    }

    // Close the file
    fclose(file);
}

// Edit an image
void edit_image(Image *image) {
    // Invert the colors of the image
    for (int i = 0; i < image->width * image->height * image->channels; i++) {
        image->data[i] = 255 - image->data[i];
    }
}

// Free an image
void free_image(Image *image) {
    free(image->data);
    free(image);
}

int main(int argc, char *argv[]) {
    // Check the number of arguments
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    // Load the input image
    Image *image = load_image(argv[1]);
    if (!image) {
        return 1;
    }

    // Edit the image
    edit_image(image);

    // Save the output image
    save_image(image, argv[2]);

    // Free the image
    free_image(image);

    return 0;
}