//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define RGB_SIZE 3

typedef struct {
    unsigned char red, green, blue;
} Pixel;

typedef struct {
    size_t width, height;
    Pixel *pixels;
} Image;

Image* load_image(const char *filename) {
    // Open the image file
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open image file '%s'\n", filename);
        return NULL;
    }

    // Read the image header
    unsigned char header[18];
    if (fread(header, sizeof(header), 1, fp) != 1) {
        fprintf(stderr, "Error: could not read image header from '%s'\n", filename);
        fclose(fp);
        return NULL;
    }

    // Check the image format
    if (strncmp((char*)header, "BM", 2) != 0) {
        fprintf(stderr, "Error: '%s' is not a valid BMP image file\n", filename);
        fclose(fp);
        return NULL;
    }

    // Read the image dimensions
    size_t width = *(unsigned int*)(header + 18);
    size_t height = *(unsigned int*)(header + 22);

    // Read the image data
    size_t data_size = width * height * RGB_SIZE;
    Pixel *pixels = (Pixel*)malloc(data_size);
    if (pixels == NULL) {
        fprintf(stderr, "Error: could not allocate memory for image data\n");
        fclose(fp);
        return NULL;
    }

    if (fread(pixels, data_size, 1, fp) != 1) {
        fprintf(stderr, "Error: could not read image data from '%s'\n", filename);
        fclose(fp);
        free(pixels);
        return NULL;
    }

    // Close the image file
    fclose(fp);

    // Create the Image struct
    Image *image = (Image*)malloc(sizeof(Image));
    if (image == NULL) {
        fprintf(stderr, "Error: could not allocate memory for image struct\n");
        free(pixels);
        return NULL;
    }

    image->width = width;
    image->height = height;
    image->pixels = pixels;

    return image;
}

void save_image(const Image *image, const char *filename) {
    // Open the image file
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open image file '%s'\n", filename);
        return;
    }

    // Write the image header
    unsigned char header[18] = {
        'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0, 40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    };

    *(unsigned int*)(header + 2) = 14 + 40 + image->width * image->height * RGB_SIZE;
    *(unsigned int*)(header + 18) = image->width;
    *(unsigned int*)(header + 22) = image->height;
    *(unsigned short*)(header + 28) = 24;
    *(unsigned short*)(header + 30) = 0;
    *(unsigned int*)(header + 34) = image->width * image->height * RGB_SIZE;

    if (fwrite(header, sizeof(header), 1, fp) != 1) {
        fprintf(stderr, "Error: could not write image header to '%s'\n", filename);
        fclose(fp);
        return;
    }

    // Write the image data
    size_t data_size = image->width * image->height * RGB_SIZE;
    if (fwrite(image->pixels, data_size, 1, fp) != 1) {
        fprintf(stderr, "Error: could not write image data to '%s'\n", filename);
        fclose(fp);
        return;
    }

    // Close the image file
    fclose(fp);
}

void invert_image(Image *image) {
    for (size_t i = 0; i < image->width * image->height; i++) {
        image->pixels[i].red = 255 - image->pixels[i].red;
        image->pixels[i].green = 255 - image->pixels[i].green;
        image->pixels[i].blue = 255 - image->pixels[i].blue;
    }
}

void grayscale_image(Image *image) {
    for (size_t i = 0; i < image->width * image->height; i++) {
        unsigned char grayscale = (image->pixels[i].red + image->pixels[i].green + image->pixels[i].blue) / 3;
        image->pixels[i].red = grayscale;
        image->pixels[i].green = grayscale;
        image->pixels[i].blue = grayscale;
    }
}

void blur_image(Image *image, int radius) {
    // Create a temporary image to store the blurred image data
    Image *temp_image = (Image*)malloc(sizeof(Image));
    if (temp_image == NULL) {
        fprintf(stderr, "Error: could not allocate memory for temporary image\n");
        return;
    }

    temp_image->width = image->width;
    temp_image->height = image->height;
    temp_image->pixels = (Pixel*)malloc(image->width * image->height * RGB_SIZE);
    if (temp_image->pixels == NULL) {
        fprintf(stderr, "Error: could not allocate memory for temporary image data\n");
        free(temp_image);
        return;
    }

    // Calculate the sum of the RGB values for each pixel and its surrounding pixels
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            int sum_red = 0, sum_green = 0, sum_blue = 0;
            int count = 0;
            for (int i = -radius; i <= radius; i++) {
                for (int j = -radius; j <= radius; j++) {
                    if (x + i >= 0 && x + i < image->width && y + j >= 0 && y + j < image->height) {
                        sum_red += image->pixels[(y + j) * image->width + (x + i)].red;
                        sum_green += image->pixels[(y + j) * image->width + (x + i)].green;
                        sum_blue += image->pixels[(y + j) * image->width + (x + i)].blue;
                        count++;
                    }
                }
            }

            // Calculate the average RGB values and store them in the temporary image
            temp_image->pixels[y * image->width + x].red = sum_red / count;
            temp_image->pixels[y * image->width + x].green = sum_green / count;
            temp_image->pixels[y * image->width + x].blue = sum_blue / count;
        }
    }

    // Copy the blurred image data back to the original image
    memcpy(image->pixels, temp_image->pixels, image->width * image->height * RGB_SIZE);

    // Free the temporary image
    free(temp_image->pixels);
    free(temp_image);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input image> <output image>\n", argv[0]);
        return 1;
    }

    // Load the input image
    Image *image = load_image(argv[1]);
    if (image == NULL) {
        return 1;
    }

    // Apply the image processing operations
    invert_image(image);
    grayscale_image(image);
    blur_image(image, 3);

    // Save the output image
    save_image(image, argv[2]);

    // Free the image
    free(image->pixels);
    free(image);

    return 0;
}