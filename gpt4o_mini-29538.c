//GPT-4o-mini DATASET v1.0 Category: Image to ASCII art converter ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100
#define ASCII_CHARS " .:-=+*%@#"
#define ASCII_CHARS_LEN 10

typedef struct {
    unsigned char r, g, b;
} Pixel;

typedef struct {
    Pixel pixels[MAX_HEIGHT][MAX_WIDTH];
    int width;
    int height;
} Image;

void load_image(const char *filename, Image *image) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "Failed to load image: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    // Simple PPM (P6) format reading
    char buffer[16];
    fgets(buffer, sizeof(buffer), fp); // Read format
    if (buffer[0] != 'P' || buffer[1] != '6') {
        fprintf(stderr, "Unsupported PPM format\n");
        fclose(fp);
        exit(EXIT_FAILURE);
    }

    // Read width, height and max color value
    fscanf(fp, "%d %d\n255\n", &image->width, &image->height);
    if (image->width > MAX_WIDTH || image->height > MAX_HEIGHT) {
        fprintf(stderr, "Image dimensions exceed limits\n");
        fclose(fp);
        exit(EXIT_FAILURE);
    }

    // Read pixel data
    fread(image->pixels, sizeof(Pixel), image->width * image->height, fp);
    fclose(fp);
}

int convert_pixel_to_ascii(const Pixel *pixel) {
    // Calculate luminance using a simple average
    int avg = (pixel->r + pixel->g + pixel->b) / 3;
    return (avg * (ASCII_CHARS_LEN - 1)) / 255; // Map to ASCII characters
}

void create_ascii_art(const Image *image, char ascii_art[MAX_HEIGHT][MAX_WIDTH + 1]) {
    for (int i = 0; i < image->height; ++i) {
        for (int j = 0; j < image->width; ++j) {
            int ascii_index = convert_pixel_to_ascii(&image->pixels[i][j]);
            ascii_art[i][j] = ASCII_CHARS[ascii_index];
        }
        ascii_art[i][image->width] = '\0'; // Null-terminate the string
    }
}

void print_ascii_art(const char ascii_art[MAX_HEIGHT][MAX_WIDTH + 1], int height) {
    for (int i = 0; i < height; ++i) {
        printf("%s\n", ascii_art[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image.ppm>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Image image;
    load_image(argv[1], &image);

    char ascii_art[MAX_HEIGHT][MAX_WIDTH + 1];
    create_ascii_art(&image, ascii_art);

    print_ascii_art(ascii_art, image.height);

    return EXIT_SUCCESS;
}