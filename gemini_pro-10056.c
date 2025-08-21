//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#define WIDTH  64
#define HEIGHT 64
#define DEPTH  8

#define PI 3.14159265f

typedef struct {
    uint8_t r, g, b, a;
} color_t;

typedef struct {
    uint8_t *data;
    int width, height, depth;
} image_t;

image_t *image_new(int width, int height, int depth) {
    image_t *image = malloc(sizeof(image_t));
    if (!image) return NULL;

    image->width = width;
    image->height = height;
    image->depth = depth;

    image->data = malloc(width * height * depth);
    if (!image->data) {
        free(image);
        return NULL;
    }

    return image;
}

void image_free(image_t *image) {
    if (!image) return;

    free(image->data);
    free(image);
}

int image_set_pixel(image_t *image, int x, int y, color_t color) {
    if (!image || x < 0 || x >= image->width || y < 0 || y >= image->height) return -1;

    int index = (y * image->width + x) * image->depth;
    image->data[index + 0] = color.r;
    image->data[index + 1] = color.g;
    image->data[index + 2] = color.b;
    image->data[index + 3] = color.a;

    return 0;
}

color_t image_get_pixel(image_t *image, int x, int y) {
    if (!image || x < 0 || x >= image->width || y < 0 || y >= image->height) return (color_t){0, 0, 0, 0};

    int index = (y * image->width + x) * image->depth;
    return (color_t){
        image->data[index + 0],
        image->data[index + 1],
        image->data[index + 2],
        image->data[index + 3],
    };
}

int image_save(image_t *image, const char *filename) {
    if (!image || !filename) return -1;

    FILE *file = fopen(filename, "wb");
    if (!file) return -1;

    // Write the BMP header
    fprintf(file, "BM");
    uint32_t filesize = image->width * image->height * image->depth + 54;
    fwrite(&filesize, 4, 1, file);
    uint32_t reserved = 0;
    fwrite(&reserved, 4, 1, file);
    uint32_t offset = 54;
    fwrite(&offset, 4, 1, file);

    // Write the DIB header
    uint32_t headersize = 40;
    fwrite(&headersize, 4, 1, file);
    int32_t width = image->width;
    fwrite(&width, 4, 1, file);
    int32_t height = image->height;
    fwrite(&height, 4, 1, file);
    uint16_t planes = 1;
    fwrite(&planes, 2, 1, file);
    uint16_t bitcount = image->depth * 8;
    fwrite(&bitcount, 2, 1, file);

    uint32_t compression = 0;
    fwrite(&compression, 4, 1, file);
    uint32_t imagesize = image->width * image->height * image->depth;
    fwrite(&imagesize, 4, 1, file);
    int32_t xresolution = 2835;
    fwrite(&xresolution, 4, 1, file);
    int32_t yresolution = 2835;
    fwrite(&yresolution, 4, 1, file);
    uint32_t numcolors = 0;
    fwrite(&numcolors, 4, 1, file);
    uint32_t importantcolors = 0;
    fwrite(&importantcolors, 4, 1, file);

    // Write the image data
    fwrite(image->data, 1, imagesize, file);

    fclose(file);

    return 0;
}

int main() {
    image_t *image = image_new(WIDTH, HEIGHT, DEPTH);
    if (!image) return -1;

    // Draw a circle
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            float dx = x - WIDTH / 2.0f;
            float dy = y - HEIGHT / 2.0f;
            float distance = sqrtf(dx * dx + dy * dy);
            if (distance < WIDTH / 4.0f) {
                image_set_pixel(image, x, y, (color_t){255, 255, 255, 255});
            }
        }
    }

    // Draw a sine wave
    for (int x = 0; x < WIDTH; x++) {
        int y = (int)(HEIGHT / 2.0f + 20.0f * sinf(x * PI / 180.0f));
        image_set_pixel(image, x, y, (color_t){255, 0, 0, 255});
    }

    // Save the image
    image_save(image, "output.bmp");

    image_free(image);

    return 0;
}