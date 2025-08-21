//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: portable
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned int width;
    unsigned int height;
    unsigned char *data;
} Image;

Image *load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        return NULL;
    }

    // Read the header
    unsigned char header[18];
    if (fread(header, 1, 18, fp) != 18) {
        fclose(fp);
        return NULL;
    }

    // Check if the file is a BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fclose(fp);
        return NULL;
    }

    // Read the image dimensions
    unsigned int width = *(unsigned int *)&header[18];
    unsigned int height = *(unsigned int *)&header[22];

    // Read the image data
    unsigned char *data = malloc(width * height * 3);
    if (fread(data, 1, width * height * 3, fp) != width * height * 3) {
        free(data);
        fclose(fp);
        return NULL;
    }

    fclose(fp);

    // Create the Image struct
    Image *image = malloc(sizeof(Image));
    image->width = width;
    image->height = height;
    image->data = data;

    return image;
}

void free_image(Image *image) {
    free(image->data);
    free(image);
}

void flip_image_horizontally(Image *image) {
    for (unsigned int y = 0; y < image->height; y++) {
        for (unsigned int x = 0; x < image->width / 2; x++) {
            unsigned char tmp = image->data[y * image->width + x];
            image->data[y * image->width + x] = image->data[y * image->width + image->width - x - 1];
            image->data[y * image->width + image->width - x - 1] = tmp;
        }
    }
}

void flip_image_vertically(Image *image) {
    for (unsigned int y = 0; y < image->height / 2; y++) {
        for (unsigned int x = 0; x < image->width; x++) {
            unsigned char tmp = image->data[y * image->width + x];
            image->data[y * image->width + x] = image->data[(image->height - y - 1) * image->width + x];
            image->data[(image->height - y - 1) * image->width + x] = tmp;
        }
    }
}

void change_image_brightness(Image *image, int brightness) {
    for (unsigned int y = 0; y < image->height; y++) {
        for (unsigned int x = 0; x < image->width; x++) {
            int r = image->data[y * image->width + x * 3 + 0] + brightness;
            int g = image->data[y * image->width + x * 3 + 1] + brightness;
            int b = image->data[y * image->width + x * 3 + 2] + brightness;

            r = r > 255 ? 255 : r;
            g = g > 255 ? 255 : g;
            b = b > 255 ? 255 : b;

            image->data[y * image->width + x * 3 + 0] = r;
            image->data[y * image->width + x * 3 + 1] = g;
            image->data[y * image->width + x * 3 + 2] = b;
        }
    }
}

void change_image_contrast(Image *image, float contrast) {
    for (unsigned int y = 0; y < image->height; y++) {
        for (unsigned int x = 0; x < image->width; x++) {
            int r = image->data[y * image->width + x * 3 + 0];
            int g = image->data[y * image->width + x * 3 + 1];
            int b = image->data[y * image->width + x * 3 + 2];

            r = (r - 128) * contrast + 128;
            g = (g - 128) * contrast + 128;
            b = (b - 128) * contrast + 128;

            r = r > 255 ? 255 : r;
            g = g > 255 ? 255 : g;
            b = b > 255 ? 255 : b;

            image->data[y * image->width + x * 3 + 0] = r;
            image->data[y * image->width + x * 3 + 1] = g;
            image->data[y * image->width + x * 3 + 2] = b;
        }
    }
}

void save_image(const Image *image, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        return;
    }

    // Write the header
    unsigned char header[18] = {
        'B', 'M',                   // Magic number
        0, 0, 0, 0,                 // File size (placeholder)
        0, 0,                       // Reserved
        0, 0,                       // Offset to image data
        40, 0, 0, 0,               // Header size
        0, 0, 0, 0,               // Image width
        0, 0, 0, 0,               // Image height
        1, 0,                       // Number of color planes
        24, 0,                     // Bits per pixel
        0, 0, 0, 0,               // Compression type
        0, 0, 0, 0,               // Image size (placeholder)
        0, 0, 0, 0,               // Horizontal resolution
        0, 0, 0, 0,               // Vertical resolution
        0, 0, 0, 0,               // Number of colors in palette
        0, 0, 0, 0,               // Number of important colors
    };

    *(unsigned int *)&header[2] = 14 + 40 + image->width * image->height * 3;
    *(unsigned int *)&header[18] = image->width;
    *(unsigned int *)&header[22] = image->height;

    fwrite(header, 1, 18, fp);

    // Write the image data
    fwrite(image->data, 1, image->width * image->height * 3, fp);

    fclose(fp);
}

int main() {
    Image *image = load_image("image.bmp");
    if (image == NULL) {
        printf("Error loading image\n");
        return 1;
    }

    // Flip the image horizontally
    flip_image_horizontally(image);

    // Flip the image vertically
    flip_image_vertically(image);

    // Change the image brightness
    change_image_brightness(image, 50);

    // Change the image contrast
    change_image_contrast(image, 1.5);

    // Save the image
    save_image(image, "output.bmp");

    free_image(image);

    return 0;
}