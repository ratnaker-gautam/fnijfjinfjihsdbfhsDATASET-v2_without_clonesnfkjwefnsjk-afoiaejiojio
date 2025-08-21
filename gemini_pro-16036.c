//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

typedef struct {
    unsigned char r, g, b;
} pixel_t;

typedef struct {
    int width, height;
    pixel_t pixels[MAX_WIDTH * MAX_HEIGHT];
} image_t;

void read_image(image_t *image, char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("fopen");
        exit(1);
    }

    fread(&image->width, sizeof(int), 1, fp);
    fread(&image->height, sizeof(int), 1, fp);
    fread(image->pixels, sizeof(pixel_t), image->width * image->height, fp);
    fclose(fp);
}

void write_image(image_t *image, char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("fopen");
        exit(1);
    }

    fwrite(&image->width, sizeof(int), 1, fp);
    fwrite(&image->height, sizeof(int), 1, fp);
    fwrite(image->pixels, sizeof(pixel_t), image->width * image->height, fp);
    fclose(fp);
}

void invert_image(image_t *image) {
    for (int i = 0; i < image->width * image->height; i++) {
        image->pixels[i].r = 255 - image->pixels[i].r;
        image->pixels[i].g = 255 - image->pixels[i].g;
        image->pixels[i].b = 255 - image->pixels[i].b;
    }
}

void grayscale_image(image_t *image) {
    for (int i = 0; i < image->width * image->height; i++) {
        int gray = (image->pixels[i].r + image->pixels[i].g + image->pixels[i].b) / 3;
        image->pixels[i].r = gray;
        image->pixels[i].g = gray;
        image->pixels[i].b = gray;
    }
}

void rotate_image(image_t *image, float angle) {
    float radians = angle * M_PI / 180;
    int new_width = abs(image->width * cos(radians)) + abs(image->height * sin(radians));
    int new_height = abs(image->width * sin(radians)) + abs(image->height * cos(radians));

    image_t rotated_image = {0};
    rotated_image.width = new_width;
    rotated_image.height = new_height;

    for (int x = 0; x < new_width; x++) {
        for (int y = 0; y < new_height; y++) {
            int old_x = (x - new_width / 2) * cos(radians) + (y - new_height / 2) * sin(radians) + image->width / 2;
            int old_y = -(x - new_width / 2) * sin(radians) + (y - new_height / 2) * cos(radians) + image->height / 2;

            if (old_x >= 0 && old_x < image->width && old_y >= 0 && old_y < image->height) {
                rotated_image.pixels[x + y * new_width] = image->pixels[old_x + old_y * image->width];
            }
        }
    }

    *image = rotated_image;
}

int main(int argc, char *argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s <input-image> <output-image> <operation>\n", argv[0]);
        exit(1);
    }

    char *input_image = argv[1];
    char *output_image = argv[2];
    char *operation = argv[3];

    image_t image = {0};
    read_image(&image, input_image);

    if (strcmp(operation, "invert") == 0) {
        invert_image(&image);
    } else if (strcmp(operation, "grayscale") == 0) {
        grayscale_image(&image);
    } else if (strcmp(operation, "rotate") == 0) {
        float angle = atof(argv[4]);
        rotate_image(&image, angle);
    }

    write_image(&image, output_image);

    return 0;
}