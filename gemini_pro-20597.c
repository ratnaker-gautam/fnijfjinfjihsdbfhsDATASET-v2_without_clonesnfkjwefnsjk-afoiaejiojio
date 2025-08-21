//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_WIDTH 1000
#define MAX_HEIGHT 1000

typedef struct {
    unsigned char r, g, b;
} pixel_t;

typedef struct {
    int width, height;
    pixel_t data[MAX_WIDTH * MAX_HEIGHT];
} image_t;

image_t* load_image(const char* filename) {
    FILE* fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("fopen");
        return NULL;
    }

    image_t* image = malloc(sizeof(image_t));
    if (image == NULL) {
        perror("malloc");
        fclose(fp);
        return NULL;
    }

    fscanf(fp, "P6\n%d %d\n255\n", &image->width, &image->height);

    fread(image->data, sizeof(pixel_t), image->width * image->height, fp);

    fclose(fp);

    return image;
}

void free_image(image_t* image) {
    free(image->data);
    free(image);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <image.ppm>\n", argv[0]);
        return 1;
    }

    image_t* image = load_image(argv[1]);
    if (image == NULL) {
        return 1;
    }

    // Convert the image to ASCII art.

    char* ascii_art = malloc(image->width * image->height + 1);
    if (ascii_art == NULL) {
        perror("malloc");
        free_image(image);
        return 1;
    }

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            pixel_t pixel = image->data[y * image->width + x];
            double lightness = (0.2126 * pixel.r + 0.7152 * pixel.g + 0.0722 * pixel.b) / 255.0;
            char c = lightness > 0.5 ? '#' : ' ';
            ascii_art[y * image->width + x] = c;
        }
        ascii_art[y * image->width + image->width] = '\n';
    }
    ascii_art[image->width * image->height] = '\0';

    // Print the ASCII art.

    printf("%s", ascii_art);

    // Free the memory.

    free(ascii_art);
    free_image(image);

    return 0;
}