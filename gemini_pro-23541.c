//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WIDTH 800
#define MAX_HEIGHT 600

typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

typedef struct {
    char *data;
    int width;
    int height;
} AsciiImage;

Image *load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return NULL;
    }

    // Read header
    char header[2];
    if (fread(header, 1, 2, fp) != 2) {
        fprintf(stderr, "Error: could not read header from file %s\n", filename);
        fclose(fp);
        return NULL;
    }

    // Check if file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: file %s is not a valid BMP file\n", filename);
        fclose(fp);
        return NULL;
    }

    // Read width and height
    unsigned int file_size, reserved1, reserved2, offset, header_size, width, height, num_planes, bits_per_pixel;
    if (fread(&file_size, 4, 1, fp) != 1 || fread(&reserved1, 4, 1, fp) != 1 || fread(&reserved2, 4, 1, fp) != 1 || fread(&offset, 4, 1, fp) != 1 || fread(&header_size, 4, 1, fp) != 1) {
        fprintf(stderr, "Error: could not read header from file %s\n", filename);
        fclose(fp);
        return NULL;
    }

    if (fread(&width, 4, 1, fp) != 1 || fread(&height, 4, 1, fp) != 1) {
        fprintf(stderr, "Error: could not read image dimensions from file %s\n", filename);
        fclose(fp);
        return NULL;
    }

    if (fread(&num_planes, 2, 1, fp) != 1 || fread(&bits_per_pixel, 2, 1, fp) != 1) {
        fprintf(stderr, "Error: could not read image properties from file %s\n", filename);
        fclose(fp);
        return NULL;
    }

    // Check if image is a 24-bit RGB image
    if (num_planes != 1 || bits_per_pixel != 24) {
        fprintf(stderr, "Error: file %s is not a 24-bit RGB image\n", filename);
        fclose(fp);
        return NULL;
    }

    // Read image data
    unsigned char *data = malloc(width * height * 3);
    if (!data) {
        fprintf(stderr, "Error: could not allocate memory for image data\n");
        fclose(fp);
        return NULL;
    }

    if (fread(data, 1, width * height * 3, fp) != width * height * 3) {
        fprintf(stderr, "Error: could not read image data from file %s\n", filename);
        fclose(fp);
        free(data);
        return NULL;
    }

    fclose(fp);

    // Create image struct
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

void free_image(Image *image) {
    if (image) {
        if (image->data) {
            free(image->data);
        }
        free(image);
    }
}

AsciiImage *convert_image_to_ascii(Image *image) {
    int width = image->width;
    int height = image->height;

    // Create ASCII image struct
    AsciiImage *ascii_image = malloc(sizeof(AsciiImage));
    if (!ascii_image) {
        fprintf(stderr, "Error: could not allocate memory for ASCII image struct\n");
        return NULL;
    }

    // Allocate memory for ASCII image data
    ascii_image->data = malloc(width * height * 2);
    if (!ascii_image->data) {
        fprintf(stderr, "Error: could not allocate memory for ASCII image data\n");
        free(ascii_image);
        return NULL;
    }

    // Convert image data to ASCII
    char *data = ascii_image->data;
    unsigned char *image_data = image->data;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Get pixel color
            unsigned char r = image_data[3 * (y * width + x)];
            unsigned char g = image_data[3 * (y * width + x) + 1];
            unsigned char b = image_data[3 * (y * width + x) + 2];

            // Convert pixel color to grayscale
            unsigned char grayscale = (r + g + b) / 3;

            // Map grayscale value to ASCII character
            // ASCII characters from darkest to lightest: █▓▒░
            char character;
            switch (grayscale) {
                // 0 to 25 is █
                case 0 ... 25:
                    character = '█';
                    break;
                // 26 to 50 is ▓
                case 26 ... 50:
                    character = '▓';
                    break;
                // 51 to 75 is ▒
                case 51 ... 75:
                    character = '▒';
                    break;
                // 76 to 100 is ░
                case 76 ... 100:
                    character = '░';
                    break;
                // Default to ░
                default:
                    character = '░';
            }

            // Store ASCII character in data
            data[2 * (y * width + x)] = character;
            data[2 * (y * width + x) + 1] = ' ';
        }
    }

    ascii_image->width = width;
    ascii_image->height = height;

    return ascii_image;
}

void free_ascii_image(AsciiImage *ascii_image) {
    if (ascii_image) {
        if (ascii_image->data) {
            free(ascii_image->data);
        }
        free(ascii_image);
    }
}

void print_ascii_image(AsciiImage *ascii_image) {
    for (int y = 0; y < ascii_image->height; y++) {
        for (int x = 0; x < ascii_image->width; x++) {
            printf("%c", ascii_image->data[2 * (y * ascii_image->width + x)]);
        }
        printf("\n");
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s image.bmp\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Load image
    Image *image = load_image(argv[1]);
    if (!image) {
        return EXIT_FAILURE;
    }

    // Convert image to ASCII
    AsciiImage *ascii_image = convert_image_to_ascii(image);
    if (!ascii_image) {
        free_image(image);
        return EXIT_FAILURE;
    }

    // Print ASCII image
    print_ascii_image(ascii_image);

    // Free memory
    free_ascii_image(ascii_image);
    free_image(image);

    return EXIT_SUCCESS;
}