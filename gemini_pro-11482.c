//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Image data structure
typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

// Function to read an image from a file
Image *read_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        return NULL;
    }

    // Read the header
    unsigned char header[14];
    if (fread(header, 1, 14, fp) != 14) {
        fclose(fp);
        return NULL;
    }

    // Check if the file is a valid BMP image
    if (header[0] != 'B' || header[1] != 'M') {
        fclose(fp);
        return NULL;
    }

    // Read the image dimensions
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Read the image data
    unsigned char *data = malloc(width * height * 3);
    if (data == NULL) {
        fclose(fp);
        return NULL;
    }
    if (fread(data, 1, width * height * 3, fp) != width * height * 3) {
        fclose(fp);
        free(data);
        return NULL;
    }

    fclose(fp);

    // Create the image struct
    Image *image = malloc(sizeof(Image));
    if (image == NULL) {
        free(data);
        return NULL;
    }
    image->width = width;
    image->height = height;
    image->data = data;

    return image;
}

// Function to write an image to a file
int write_image(const char *filename, Image *image) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        return -1;
    }

    // Write the header
    unsigned char header[14] = {
        'B', 'M',                 // Magic number
        0, 0, 0, 0,               // File size (placeholder)
        0, 0,                     // Reserved
        0, 0,                     // Offset to image data
    };
    *(int *)&header[2] = 14 + image->width * image->height * 3; // File size
    *(int *)&header[10] = 14 + image->width * image->height * 3; // Offset to image data
    if (fwrite(header, 1, 14, fp) != 14) {
        fclose(fp);
        return -1;
    }

    // Write the image data
    if (fwrite(image->data, 1, image->width * image->height * 3, fp) != image->width * image->height * 3) {
        fclose(fp);
        return -1;
    }

    fclose(fp);

    return 0;
}

// Function to apply a filter to an image
void apply_filter(Image *image, int filter) {
    // Iterate over each pixel in the image
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            // Get the pixel's RGB values
            unsigned char r = image->data[y * image->width * 3 + x * 3];
            unsigned char g = image->data[y * image->width * 3 + x * 3 + 1];
            unsigned char b = image->data[y * image->width * 3 + x * 3 + 2];

            // Apply the filter to the pixel
            switch (filter) {
                case 0: // Grayscale
                    r = g = b = (r + g + b) / 3;
                    break;
                case 1: // Sepia
                    r = (r * 0.393) + (g * 0.769) + (b * 0.189);
                    g = (r * 0.349) + (g * 0.686) + (b * 0.168);
                    b = (r * 0.272) + (g * 0.534) + (b * 0.131);
                    break;
                case 2: // Edge detection
                    int dx = (image->data[y * image->width * 3 + (x + 1) * 3] - image->data[y * image->width * 3 + (x - 1) * 3]);
                    int dy = (image->data[(y + 1) * image->width * 3 + x * 3] - image->data[(y - 1) * image->width * 3 + x * 3]);
                    r = g = b = abs(dx) + abs(dy);
                    break;
            }

            // Set the pixel's RGB values
            image->data[y * image->width * 3 + x * 3] = r;
            image->data[y * image->width * 3 + x * 3 + 1] = g;
            image->data[y * image->width * 3 + x * 3 + 2] = b;
        }
    }
}

int main(int argc, char **argv) {
    // Check if the user specified an input and output file
    if (argc != 3) {
        printf("Usage: %s <input file> <output file>\n", argv[0]);
        return 1;
    }

    // Read the input image
    Image *image = read_image(argv[1]);
    if (image == NULL) {
        printf("Error: Could not read input image: %s\n", argv[1]);
        return 1;
    }

    // Apply the filter to the image
    apply_filter(image, 0);

    // Write the output image
    if (write_image(argv[2], image) != 0) {
        printf("Error: Could not write output image: %s\n", argv[2]);
        return 1;
    }

    // Free the image data
    free(image->data);
    free(image);

    return 0;
}