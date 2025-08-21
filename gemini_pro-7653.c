//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define CHANNELS 3

typedef struct {
    unsigned char r, g, b;
} pixel_t;

typedef struct {
    pixel_t data[WIDTH * HEIGHT];
    int width, height;
} image_t;

image_t* load_image(const char* filename) {
    FILE* fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return NULL;
    }

    image_t* image = malloc(sizeof(image_t));
    if (!image) {
        fprintf(stderr, "Error allocating memory for image\n");
        fclose(fp);
        return NULL;
    }

    fread(image->data, sizeof(pixel_t), WIDTH * HEIGHT, fp);
    fclose(fp);

    image->width = WIDTH;
    image->height = HEIGHT;

    return image;
}

void save_image(const char* filename, image_t* image) {
    FILE* fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return;
    }

    fwrite(image->data, sizeof(pixel_t), WIDTH * HEIGHT, fp);
    fclose(fp);
}

image_t* apply_filter(image_t* image, float* filter, int filter_width, int filter_height) {
    image_t* new_image = malloc(sizeof(image_t));
    if (!new_image) {
        fprintf(stderr, "Error allocating memory for new image\n");
        return NULL;
    }

    new_image->width = image->width;
    new_image->height = image->height;

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            float r = 0, g = 0, b = 0;
            for (int fy = 0; fy < filter_height; fy++) {
                for (int fx = 0; fx < filter_width; fx++) {
                    int px = x + fx - filter_width / 2;
                    int py = y + fy - filter_height / 2;
                    if (px >= 0 && px < image->width && py >= 0 && py < image->height) {
                        r += image->data[py * image->width + px].r * filter[fy * filter_width + fx];
                        g += image->data[py * image->width + px].g * filter[fy * filter_width + fx];
                        b += image->data[py * image->width + px].b * filter[fy * filter_width + fx];
                    }
                }
            }
            new_image->data[y * image->width + x].r = r;
            new_image->data[y * image->width + x].g = g;
            new_image->data[y * image->width + x].b = b;
        }
    }

    return new_image;
}

int main() {
    image_t* image = load_image("image.jpg");
    if (!image) {
        return 1;
    }

    float filter[] = {
        0, 0, 0,
        0, 1, 0,
        0, 0, 0
    };
    image_t* new_image = apply_filter(image, filter, 3, 3);
    if (!new_image) {
        free(image);
        return 1;
    }

    save_image("new_image.jpg", new_image);
    free(image);
    free(new_image);

    return 0;
}