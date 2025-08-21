//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Image struct
typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

// Load an image from a file
Image *load_image(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return NULL;
    }

    // Read the header
    unsigned char header[54];
    if (fread(header, 54, 1, file) != 1) {
        fprintf(stderr, "Error: could not read header from file %s\n", filename);
        fclose(file);
        return NULL;
    }

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: %s is not a valid BMP file\n", filename);
        fclose(file);
        return NULL;
    }

    // Get the image dimensions
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Allocate memory for the image data
    unsigned char *data = malloc(width * height * 3);
    if (!data) {
        fprintf(stderr, "Error: could not allocate memory for image data\n");
        fclose(file);
        return NULL;
    }

    // Read the image data
    if (fread(data, width * height * 3, 1, file) != 1) {
        fprintf(stderr, "Error: could not read image data from file %s\n", filename);
        fclose(file);
        free(data);
        return NULL;
    }

    fclose(file);

    // Create the image struct
    Image *image = malloc(sizeof(Image));
    if (!image) {
        fprintf(stderr, "Error: could not allocate memory for image struct\n");
        free(data);
        return NULL;
    }

    image->width = width;
    image->height = height;
    image->data = data;

    return image;
}

// Save an image to a file
void save_image(const Image *image, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return;
    }

    // Write the header
    unsigned char header[54] = {
        'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0, 40, 0, 0, 0,
        (unsigned char)image->width, 0, 0, 0, (unsigned char)image->height, 0, 0, 0,
        1, 0, 24, 0
    };

    *(int *)&header[18] = image->width;
    *(int *)&header[22] = image->height;

    if (fwrite(header, 54, 1, file) != 1) {
        fprintf(stderr, "Error: could not write header to file %s\n", filename);
        fclose(file);
        return;
    }

    // Write the image data
    if (fwrite(image->data, image->width * image->height * 3, 1, file) != 1) {
        fprintf(stderr, "Error: could not write image data to file %s\n", filename);
        fclose(file);
        return;
    }

    fclose(file);
}

// Invert the colors of an image
void invert_colors(Image *image) {
    for (int i = 0; i < image->width * image->height * 3; i += 3) {
        image->data[i + 0] = 255 - image->data[i + 0];
        image->data[i + 1] = 255 - image->data[i + 1];
        image->data[i + 2] = 255 - image->data[i + 2];
    }
}

// Blur an image
void blur(Image *image) {
    // Create a temporary image to store the blurred data
    unsigned char *blurred_data = malloc(image->width * image->height * 3);
    if (!blurred_data) {
        fprintf(stderr, "Error: could not allocate memory for blurred image data\n");
        return;
    }

    // Blur the image
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            int sum_r = 0;
            int sum_g = 0;
            int sum_b = 0;
            int count = 0;

            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    int sx = x + dx;
                    int sy = y + dy;

                    if (sx >= 0 && sx < image->width && sy >= 0 && sy < image->height) {
                        sum_r += image->data[sy * image->width * 3 + sx * 3 + 0];
                        sum_g += image->data[sy * image->width * 3 + sx * 3 + 1];
                        sum_b += image->data[sy * image->width * 3 + sx * 3 + 2];
                        count++;
                    }
                }
            }

            blurred_data[y * image->width * 3 + x * 3 + 0] = sum_r / count;
            blurred_data[y * image->width * 3 + x * 3 + 1] = sum_g / count;
            blurred_data[y * image->width * 3 + x * 3 + 2] = sum_b / count;
        }
    }

    // Copy the blurred data back to the original image
    memcpy(image->data, blurred_data, image->width * image->height * 3);

    // Free the temporary image data
    free(blurred_data);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input image> <output image>\n", argv[0]);
        return 1;
    }

    // Load the input image
    Image *image = load_image(argv[1]);
    if (!image) {
        return 1;
    }

    // Invert the colors of the image
    invert_colors(image);

    // Blur the image
    blur(image);

    // Save the output image
    save_image(image, argv[2]);

    // Free the image struct
    free(image->data);
    free(image);

    return 0;
}