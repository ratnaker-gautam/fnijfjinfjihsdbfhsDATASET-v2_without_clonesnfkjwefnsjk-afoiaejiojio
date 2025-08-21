//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

typedef struct {
    unsigned char r, g, b;
} pixel_t;

typedef struct {
    int width, height;
    pixel_t *pixels;
} image_t;

image_t *image_new(int width, int height) {
    image_t *image = malloc(sizeof(image_t));
    if (!image) {
        return NULL;
    }
    image->width = width;
    image->height = height;
    image->pixels = malloc(sizeof(pixel_t) * width * height);
    if (!image->pixels) {
        free(image);
        return NULL;
    }
    return image;
}

void image_free(image_t *image) {
    free(image->pixels);
    free(image);
}

int image_load(image_t *image, char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        return -1;
    }
    fread(&image->width, sizeof(int), 1, fp);
    fread(&image->height, sizeof(int), 1, fp);
    fread(image->pixels, sizeof(pixel_t), image->width * image->height, fp);
    fclose(fp);
    return 0;
}

int image_save(image_t *image, char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        return -1;
    }
    fwrite(&image->width, sizeof(int), 1, fp);
    fwrite(&image->height, sizeof(int), 1, fp);
    fwrite(image->pixels, sizeof(pixel_t), image->width * image->height, fp);
    fclose(fp);
    return 0;
}

void image_invert(image_t *image) {
    int i;
    for (i = 0; i < image->width * image->height; i++) {
        image->pixels[i].r = 255 - image->pixels[i].r;
        image->pixels[i].g = 255 - image->pixels[i].g;
        image->pixels[i].b = 255 - image->pixels[i].b;
    }
}

void image_grayscale(image_t *image) {
    int i;
    for (i = 0; i < image->width * image->height; i++) {
        unsigned char gray = (image->pixels[i].r + image->pixels[i].g + image->pixels[i].b) / 3;
        image->pixels[i].r = gray;
        image->pixels[i].g = gray;
        image->pixels[i].b = gray;
    }
}

void image_rotate_90(image_t *image) {
    int i, j;
    pixel_t *new_pixels = malloc(sizeof(pixel_t) * image->width * image->height);
    if (!new_pixels) {
        return;
    }
    for (i = 0; i < image->width; i++) {
        for (j = 0; j < image->height; j++) {
            new_pixels[i * image->height + j] = image->pixels[j * image->width + i];
        }
    }
    free(image->pixels);
    image->pixels = new_pixels;
    int tmp = image->width;
    image->width = image->height;
    image->height = tmp;
}

void image_flip_horizontal(image_t *image) {
    int i, j;
    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width / 2; j++) {
            pixel_t tmp = image->pixels[i * image->width + j];
            image->pixels[i * image->width + j] = image->pixels[i * image->width + image->width - 1 - j];
            image->pixels[i * image->width + image->width - 1 - j] = tmp;
        }
    }
}

void image_flip_vertical(image_t *image) {
    int i, j;
    for (i = 0; i < image->height / 2; i++) {
        for (j = 0; j < image->width; j++) {
            pixel_t tmp = image->pixels[i * image->width + j];
            image->pixels[i * image->width + j] = image->pixels[(image->height - 1 - i) * image->width + j];
            image->pixels[(image->height - 1 - i) * image->width + j] = tmp;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <input image file> [<output image file>]\n", argv[0]);
        return 1;
    }
    image_t *image = image_new(MAX_WIDTH, MAX_HEIGHT);
    if (!image) {
        printf("Error: Could not allocate memory for image.\n");
        return 1;
    }
    if (image_load(image, argv[1]) != 0) {
        printf("Error: Could not load image file.\n");
        image_free(image);
        return 1;
    }
    char *output_filename = NULL;
    if (argc >= 3) {
        output_filename = argv[2];
    }
    image_invert(image);
    image_grayscale(image);
    image_rotate_90(image);
    image_flip_horizontal(image);
    image_flip_vertical(image);
    if (output_filename) {
        if (image_save(image, output_filename) != 0) {
            printf("Error: Could not save image file.\n");
            image_free(image);
            return 1;
        }
    } else {
        FILE *fp = fopen("output.bmp", "wb");
        if (!fp) {
            printf("Error: Could not open output file.\n");
            image_free(image);
            return 1;
        }
        fwrite(&image->width, sizeof(int), 1, fp);
        fwrite(&image->height, sizeof(int), 1, fp);
        fwrite(image->pixels, sizeof(pixel_t), image->width * image->height, fp);
        fclose(fp);
    }
    image_free(image);
    return 0;
}