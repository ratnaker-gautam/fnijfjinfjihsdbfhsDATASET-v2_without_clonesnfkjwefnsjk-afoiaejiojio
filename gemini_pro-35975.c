//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

typedef struct {
    unsigned char r, g, b;
} pixel;

typedef struct {
    int width, height;
    pixel data[MAX_WIDTH * MAX_HEIGHT];
} image;

image *load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return NULL;
    }

    image *img = malloc(sizeof(image));
    if (!img) {
        fprintf(stderr, "Error allocating memory for image\n");
        fclose(fp);
        return NULL;
    }

    fscanf(fp, "P3\n%d %d\n255\n", &img->width, &img->height);

    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            fscanf(fp, "%hhu %hhu %hhu", &img->data[y * img->width + x].r, &img->data[y * img->width + x].g, &img->data[y * img->width + x].b);
        }
    }

    fclose(fp);

    return img;
}

void save_image(const image *img, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return;
    }

    fprintf(fp, "P3\n%d %d\n255\n", img->width, img->height);

    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            fprintf(fp, "%hhu %hhu %hhu ", img->data[y * img->width + x].r, img->data[y * img->width + x].g, img->data[y * img->width + x].b);
        }
    }

    fclose(fp);
}

void flip_image(image *img) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width / 2; x++) {
            pixel tmp = img->data[y * img->width + x];
            img->data[y * img->width + x] = img->data[y * img->width + img->width - x - 1];
            img->data[y * img->width + img->width - x - 1] = tmp;
        }
    }
}

void adjust_brightness(image *img, int delta) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            img->data[y * img->width + x].r += delta;
            img->data[y * img->width + x].g += delta;
            img->data[y * img->width + x].b += delta;
        }
    }
}

void adjust_contrast(image *img, float factor) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            img->data[y * img->width + x].r = (img->data[y * img->width + x].r - 128) * factor + 128;
            img->data[y * img->width + x].g = (img->data[y * img->width + x].g - 128) * factor + 128;
            img->data[y * img->width + x].b = (img->data[y * img->width + x].b - 128) * factor + 128;
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input image> [output image]\n", argv[0]);
        return 1;
    }

    image *img = load_image(argv[1]);
    if (!img) {
        return 1;
    }

    // Flip the image horizontally
    flip_image(img);

    // Adjust the brightness
    adjust_brightness(img, 50);

    // Adjust the contrast
    adjust_contrast(img, 1.5);

    // Save the image
    if (argc >= 3) {
        save_image(img, argv[2]);
    } else {
        save_image(img, "output.ppm");
    }

    free(img);

    return 0;
}