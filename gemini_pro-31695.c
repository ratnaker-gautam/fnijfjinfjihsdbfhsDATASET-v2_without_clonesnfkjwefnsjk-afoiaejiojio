//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: Romeo and Juliet
/// @Romeo: My Image Editor, a love sonnet,
/// @Juliet: A canvas, a brush, a palette, and a set of controls.

#include <stdio.h>
#include <stdlib.h>

// Pixel, the basic unit of a digital image.
typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} Pixel;

// Image, a collection of pixels to form a visual representation.
typedef struct {
    int width;
    int height;
    Pixel *pixels;
} Image;

// Create a new image with the given width and height.
Image *new_image(int width, int height) {
    Image *image = malloc(sizeof(Image));
    image->width = width;
    image->height = height;
    image->pixels = malloc(width * height * sizeof(Pixel));
    return image;
}

// Free the memory allocated for the image.
void free_image(Image *image) {
    free(image->pixels);
    free(image);
}

// Load an image from a file.
Image *load_image(char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return NULL;
    }

    int width, height;
    fread(&width, sizeof(int), 1, file);
    fread(&height, sizeof(int), 1, file);

    Image *image = new_image(width, height);
    fread(image->pixels, sizeof(Pixel), width * height, file);
    fclose(file);

    return image;
}

// Save the image to a file.
void save_image(Image *image, char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    fwrite(&image->width, sizeof(int), 1, file);
    fwrite(&image->height, sizeof(int), 1, file);
    fwrite(image->pixels, sizeof(Pixel), image->width * image->height, file);
    fclose(file);
}

// Apply a filter to the image.
void apply_filter(Image *image, int filter) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            Pixel *pixel = &image->pixels[y * image->width + x];
            switch (filter) {
                case 0: // Red filter
                    pixel->green = 0;
                    pixel->blue = 0;
                    break;
                case 1: // Green filter
                    pixel->red = 0;
                    pixel->blue = 0;
                    break;
                case 2: // Blue filter
                    pixel->red = 0;
                    pixel->green = 0;
                    break;
                case 3: // Grayscale filter
                    unsigned char gray = (pixel->red + pixel->green + pixel->blue) / 3;
                    pixel->red = gray;
                    pixel->green = gray;
                    pixel->blue = gray;
                    break;
            }
        }
    }
}

// Display the image on the screen.
void display_image(Image *image) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            Pixel *pixel = &image->pixels[y * image->width + x];
            printf("%02x%02x%02x ", pixel->red, pixel->green, pixel->blue);
        }
        printf("\n");
    }
}

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: %s <input_image> <output_image>\n", argv[0]);
        return 1;
    }

    Image *image = load_image(argv[1]);
    if (!image) {
        return 1;
    }

    display_image(image);

    // Apply a filter to the image.
    apply_filter(image, 3);

    display_image(image);

    save_image(image, argv[2]);

    free_image(image);

    return 0;
}