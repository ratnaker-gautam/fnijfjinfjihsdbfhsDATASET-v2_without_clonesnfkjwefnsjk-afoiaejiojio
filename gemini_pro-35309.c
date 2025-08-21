//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: ephemeral
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Wrap-around modular addition
#define WRAP(x,mod) ((x) >= (mod) ? ((x) - (mod)) : (x))

// Image struct
typedef struct {
    uint32_t width;
    uint32_t height;
    uint8_t *data;
} Image;

// Create a new image
Image *new_image(uint32_t width, uint32_t height) {
    Image *img = malloc(sizeof(Image));
    img->width = width;
    img->height = height;
    img->data = malloc(width * height);
    return img;
}

// Free an image
void free_image(Image *img) {
    free(img->data);
    free(img);
}

// Load an image from a file
Image *load_image(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        perror("fopen");
        return NULL;
    }

    // Read the header
    uint32_t header[13];
    if (fread(header, sizeof(uint32_t), 13, f) != 13) {
        perror("fread");
        fclose(f);
        return NULL;
    }

    // Check if the file is a valid BMP image
    if (header[0] != 0x4D42) {
        fprintf(stderr, "Error: not a valid BMP image\n");
        fclose(f);
        return NULL;
    }

    // Read the image data
    Image *img = new_image(header[4], header[5]);
    if (fread(img->data, 1, img->width * img->height, f) != img->width * img->height) {
        perror("fread");
        fclose(f);
        free_image(img);
        return NULL;
    }

    fclose(f);
    return img;
}

// Save an image to a file
void save_image(const Image *img, const char *filename) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        perror("fopen");
        return;
    }

    // Write the header
    uint32_t header[13] = {
        0x4D42, // Magic number
        img->width * img->height + 54, // File size
        0, // Reserved
        0, // Reserved
        54, // Offset to image data
        40, // Size of header
        img->width, // Width
        img->height, // Height
        1, // Color planes
        24, // Bits per pixel
        0, // Compression
        img->width * img->height * 3, // Image size
        0, // Horizontal resolution
        0, // Vertical resolution
        0, // Number of colors
        0, // Important colors
    };
    if (fwrite(header, sizeof(uint32_t), 13, f) != 13) {
        perror("fwrite");
        fclose(f);
        return;
    }

    // Write the image data
    if (fwrite(img->data, 1, img->width * img->height, f) != img->width * img->height) {
        perror("fwrite");
        fclose(f);
        return;
    }

    fclose(f);
}

// Flip an image horizontally
void flip_horizontally(Image *img) {
    for (uint32_t y = 0; y < img->height; y++) {
        for (uint32_t x = 0; x < img->width / 2; x++) {
            uint8_t tmp = img->data[y * img->width + x];
            img->data[y * img->width + x] = img->data[y * img->width + img->width - 1 - x];
            img->data[y * img->width + img->width - 1 - x] = tmp;
        }
    }
}

// Flip an image vertically
void flip_vertically(Image *img) {
    for (uint32_t y = 0; y < img->height / 2; y++) {
        for (uint32_t x = 0; x < img->width; x++) {
            uint8_t tmp = img->data[y * img->width + x];
            img->data[y * img->width + x] = img->data[(img->height - 1 - y) * img->width + x];
            img->data[(img->height - 1 - y) * img->width + x] = tmp;
        }
    }
}

// Adjust the brightness of an image
void adjust_brightness(Image *img, int delta) {
    for (uint32_t i = 0; i < img->width * img->height; i++) {
        int new_value = (int)img->data[i] + delta;
        img->data[i] = WRAP(new_value, 256);
    }
}

// Adjust the contrast of an image
void adjust_contrast(Image *img, float factor) {
    for (uint32_t i = 0; i < img->width * img->height; i++) {
        float new_value = (float)img->data[i] * factor;
        img->data[i] = WRAP((int)new_value, 256);
    }
}

// Main function
int main(int argc, char **argv) {
    // Check command-line arguments
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input> <operation> <output>\n", argv[0]);
        return 1;
    }

    // Load the input image
    Image *img = load_image(argv[1]);
    if (!img) {
        return 1;
    }

    // Perform the specified operation
    if (strcmp(argv[2], "flip_horizontally") == 0) {
        flip_horizontally(img);
    } else if (strcmp(argv[2], "flip_vertically") == 0) {
        flip_vertically(img);
    } else if (strcmp(argv[2], "adjust_brightness") == 0) {
        adjust_brightness(img, atoi(argv[3]));
    } else if (strcmp(argv[2], "adjust_contrast") == 0) {
        adjust_contrast(img, atof(argv[3]));
    } else {
        fprintf(stderr, "Error: invalid operation '%s'\n", argv[2]);
        free_image(img);
        return 1;
    }

    // Save the output image
    save_image(img, argv[3]);

    // Free the image
    free_image(img);

    return 0;
}