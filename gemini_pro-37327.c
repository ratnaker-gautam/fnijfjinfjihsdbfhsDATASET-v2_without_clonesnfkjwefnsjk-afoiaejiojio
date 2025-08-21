//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1024

typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} pixel;

typedef struct {
    int width;
    int height;
    pixel data[MAX_SIZE][MAX_SIZE];
} image;

void read_image(image *img, char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    fscanf(fp, "P3\n%d %d\n255\n", &img->width, &img->height);

    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            fscanf(fp, "%hhu %hhu %hhu ", &img->data[i][j].red, &img->data[i][j].green, &img->data[i][j].blue);
        }
    }

    fclose(fp);
}

void write_image(image *img, char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    fprintf(fp, "P3\n%d %d\n255\n", img->width, img->height);

    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            fprintf(fp, "%hhu %hhu %hhu ", img->data[i][j].red, img->data[i][j].green, img->data[i][j].blue);
        }
    }

    fclose(fp);
}

void flip_image(image *img) {
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width / 2; j++) {
            pixel tmp = img->data[i][j];
            img->data[i][j] = img->data[i][img->width - j - 1];
            img->data[i][img->width - j - 1] = tmp;
        }
    }
}

void change_brightness_contrast(image *img, double brightness, double contrast) {
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            img->data[i][j].red = (img->data[i][j].red + brightness) * contrast;
            img->data[i][j].green = (img->data[i][j].green + brightness) * contrast;
            img->data[i][j].blue = (img->data[i][j].blue + brightness) * contrast;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input_image> <output_image> <operation>\n", argv[0]);
        fprintf(stderr, "Operations:\n");
        fprintf(stderr, "  - flip\n");
        fprintf(stderr, "  - brightness <value>\n");
        fprintf(stderr, "  - contrast <value>\n");
        exit(1);
    }

    image img;
    read_image(&img, argv[1]);

    if (strcmp(argv[3], "flip") == 0) {
        flip_image(&img);
    } else if (strcmp(argv[3], "brightness") == 0) {
        double brightness = atof(argv[4]);
        change_brightness_contrast(&img, brightness, 1.0);
    } else if (strcmp(argv[3], "contrast") == 0) {
        double contrast = atof(argv[4]);
        change_brightness_contrast(&img, 0.0, contrast);
    } else {
        fprintf(stderr, "Invalid operation: %s\n", argv[3]);
        exit(1);
    }

    write_image(&img, argv[2]);

    return 0;
}