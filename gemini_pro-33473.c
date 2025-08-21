//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

// Image data structure
typedef struct {
    uint32_t width;
    uint32_t height;
    uint8_t *data;
} Image;

// Function to load an image from a file
bool load_image(Image *image, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return false;
    }

    // Read the header
    uint8_t header[18];
    if (fread(header, 1, 18, file) != 18) {
        fprintf(stderr, "Error: could not read header from file %s\n", filename);
        fclose(file);
        return false;
    }

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: file %s is not a valid BMP file\n", filename);
        fclose(file);
        return false;
    }

    // Read the image dimensions
    image->width = *(uint32_t *)(header + 18);
    image->height = *(uint32_t *)(header + 22);

    // Allocate memory for the image data
    image->data = (uint8_t *)malloc(image->width * image->height * 3);
    if (!image->data) {
        fprintf(stderr, "Error: could not allocate memory for image data\n");
        fclose(file);
        return false;
    }

    // Read the image data
    if (fread(image->data, 1, image->width * image->height * 3, file) != image->width * image->height * 3) {
        fprintf(stderr, "Error: could not read image data from file %s\n", filename);
        free(image->data);
        fclose(file);
        return false;
    }

    // Close the file
    fclose(file);

    return true;
}

// Function to save an image to a file
bool save_image(const Image *image, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return false;
    }

    // Write the header
    uint8_t header[18] = {
        'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0, 0, 0, 0, 0
    };
    *(uint32_t *)(header + 2) = image->width * image->height * 3 + 54;
    *(uint32_t *)(header + 18) = image->width;
    *(uint32_t *)(header + 22) = image->height;
    fwrite(header, 1, 18, file);

    // Write the image data
    fwrite(image->data, 1, image->width * image->height * 3, file);

    // Close the file
    fclose(file);

    return true;
}

// Function to apply a filter to an image
void apply_filter(Image *image, const float *filter) {
    // Create a temporary buffer to store the filtered image data
    uint8_t *filtered_data = (uint8_t *)malloc(image->width * image->height * 3);
    if (!filtered_data) {
        fprintf(stderr, "Error: could not allocate memory for filtered image data\n");
        return;
    }

    // Apply the filter to each pixel in the image
    for (uint32_t y = 0; y < image->height; y++) {
        for (uint32_t x = 0; x < image->width; x++) {
            // Calculate the weighted average of the neighboring pixels
            float r = 0, g = 0, b = 0;
            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (x + i < 0 || x + i >= image->width || y + j < 0 || y + j >= image->height) {
                        continue;
                    }

                    uint8_t *pixel = image->data + ((y + j) * image->width + (x + i)) * 3;
                    r += pixel[0] * filter[i + 1 + (j + 1) * 3];
                    g += pixel[1] * filter[i + 1 + (j + 1) * 3];
                    b += pixel[2] * filter[i + 1 + (j + 1) * 3];
                }
            }

            // Clamp the filtered values to the range [0, 255]
            filtered_data[(y * image->width + x) * 3 + 0] = (uint8_t)fminf(fmaxf(r, 0), 255);
            filtered_data[(y * image->width + x) * 3 + 1] = (uint8_t)fminf(fmaxf(g, 0), 255);
            filtered_data[(y * image->width + x) * 3 + 2] = (uint8_t)fminf(fmaxf(b, 0), 255);
        }
    }

    // Copy the filtered image data back to the original image
    memcpy(image->data, filtered_data, image->width * image->height * 3);

    // Free the temporary buffer
    free(filtered_data);
}

// Main function
int main(int argc, char **argv) {
    // Check if the user has provided enough arguments
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    // Load the input image
    Image input_image;
    if (!load_image(&input_image, argv[1])) {
        return 1;
    }

    // Create a filter
    float filter[] = {
        0, 0, 0,
        0, 1, 0,
        0, 0, 0
    };

    // Apply the filter to the image
    apply_filter(&input_image, filter);

    // Save the output image
    if (!save_image(&input_image, argv[2])) {
        return 1;
    }

    // Free the input image data
    free(input_image.data);

    return 0;
}