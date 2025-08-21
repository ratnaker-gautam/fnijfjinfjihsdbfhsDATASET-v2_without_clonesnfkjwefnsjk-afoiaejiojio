//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_COLORS 256

typedef struct {
    unsigned char r, g, b;
} color_t;

typedef struct {
    color_t *data;
    int width, height;
} image_t;

image_t *image_new(int width, int height) {
    image_t *image = malloc(sizeof(image_t));
    if (!image) return NULL;
    image->data = malloc(sizeof(color_t) * width * height);
    if (!image->data) {
        free(image);
        return NULL;
    }
    image->width = width;
    image->height = height;
    return image;
}

void image_free(image_t *image) {
    free(image->data);
    free(image);
}

int image_set_pixel(image_t *image, int x, int y, color_t color) {
    if (x < 0 || x >= image->width || y < 0 || y >= image->height) return -1;
    image->data[y * image->width + x] = color;
    return 0;
}

color_t image_get_pixel(image_t *image, int x, int y) {
    if (x < 0 || x >= image->width || y < 0 || y >= image->height) return (color_t){0, 0, 0};
    return image->data[y * image->width + x];
}

int image_save_ppm(image_t *image, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) return -1;
    fprintf(file, "P6\n%d %d\n255\n", image->width, image->height);
    fwrite(image->data, sizeof(color_t), image->width * image->height, file);
    fclose(file);
    return 0;
}

int main() {
    srand(time(NULL));

    image_t *image = image_new(WIDTH, HEIGHT);
    if (!image) return -1;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            color_t color = {
                .r = rand() % MAX_COLORS,
                .g = rand() % MAX_COLORS,
                .b = rand() % MAX_COLORS,
            };
            image_set_pixel(image, x, y, color);
        }
    }

    if (image_save_ppm(image, "fractal.ppm") < 0) {
        fprintf(stderr, "Error saving image\n");
        image_free(image);
        return -1;
    }

    image_free(image);
    return 0;
}