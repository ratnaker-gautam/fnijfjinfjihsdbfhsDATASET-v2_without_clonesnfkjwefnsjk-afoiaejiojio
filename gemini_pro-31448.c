//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WIDTH 800
#define MAX_HEIGHT 600

typedef struct {
    unsigned char r, g, b;
} pixel;

typedef struct {
    int width, height;
    pixel *data;
} image;

image *load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return NULL;
    }

    image *img = malloc(sizeof(image));
    if (!img) {
        fprintf(stderr, "Error: could not allocate memory for image\n");
        fclose(fp);
        return NULL;
    }

    // Read header
    char header[15];
    fread(header, sizeof(char), 15, fp);
    if (strncmp(header, "P6\n", 3)) {
        fprintf(stderr, "Error: invalid PPM file header\n");
        fclose(fp);
        free(img);
        return NULL;
    }

    // Read width and height
    int width, height;
    fscanf(fp, "%d %d\n", &width, &height);
    if (width > MAX_WIDTH || height > MAX_HEIGHT) {
        fprintf(stderr, "Error: image is too large\n");
        fclose(fp);
        free(img);
        return NULL;
    }

    img->width = width;
    img->height = height;

    // Read maximum value
    int max_value;
    fscanf(fp, "%d\n", &max_value);
    if (max_value != 255) {
        fprintf(stderr, "Error: invalid PPM file format\n");
        fclose(fp);
        free(img);
        return NULL;
    }

    // Allocate memory for image data
    img->data = malloc(sizeof(pixel) * width * height);
    if (!img->data) {
        fprintf(stderr, "Error: could not allocate memory for image data\n");
        fclose(fp);
        free(img);
        return NULL;
    }

    // Read image data
    fread(img->data, sizeof(pixel), width * height, fp);

    fclose(fp);

    return img;
}

void free_image(image *img) {
    free(img->data);
    free(img);
}

void convert_to_ascii(image *img) {
    // Create a 2D array of characters to store the ASCII art
    char **ascii = malloc(sizeof(char *) * img->height);
    for (int i = 0; i < img->height; i++) {
        ascii[i] = malloc(sizeof(char) * img->width);
    }

    // Convert each pixel to an ASCII character
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            pixel p = img->data[y * img->width + x];
            double brightness = (p.r + p.g + p.b) / 3.0;
            char c;
            if (brightness < 32) {
                c = '#';
            } else if (brightness < 64) {
                c = '&';
            } else if (brightness < 96) {
                c = '%';
            } else if (brightness < 128) {
                c = '@';
            } else if (brightness < 160) {
                c = '!';
            } else if (brightness < 192) {
                c = '*';
            } else if (brightness < 224) {
                c = '-';
            } else {
                c = ' ';
            }
            ascii[y][x] = c;
        }
    }

    // Print the ASCII art
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            printf("%c", ascii[y][x]);
        }
        printf("\n");
    }

    // Free the memory allocated for the ASCII art
    for (int i = 0; i < img->height; i++) {
        free(ascii[i]);
    }
    free(ascii);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
        return 1;
    }

    image *img = load_image(argv[1]);
    if (!img) {
        return 1;
    }

    convert_to_ascii(img);

    free_image(img);

    return 0;
}