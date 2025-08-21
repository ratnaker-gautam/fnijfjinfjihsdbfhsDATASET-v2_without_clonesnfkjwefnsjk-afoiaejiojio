//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 768

typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} Pixel;

typedef struct {
    int width;
    int height;
    Pixel pixels[MAX_WIDTH * MAX_HEIGHT];
} Image;

Image* load_image(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        return NULL;
    }

    Image* image = malloc(sizeof(Image));
    if (image == NULL) {
        fclose(file);
        return NULL;
    }

    fread(&image->width, sizeof(int), 1, file);
    fread(&image->height, sizeof(int), 1, file);
    fread(image->pixels, sizeof(Pixel), image->width * image->height, file);

    fclose(file);

    return image;
}

void save_image(const Image* image, const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        return;
    }

    fwrite(&image->width, sizeof(int), 1, file);
    fwrite(&image->height, sizeof(int), 1, file);
    fwrite(image->pixels, sizeof(Pixel), image->width * image->height, file);

    fclose(file);
}

void invert_colors(Image* image) {
    for (int i = 0; i < image->width * image->height; i++) {
        image->pixels[i].red = 255 - image->pixels[i].red;
        image->pixels[i].green = 255 - image->pixels[i].green;
        image->pixels[i].blue = 255 - image->pixels[i].blue;
    }
}

void grayscale(Image* image) {
    for (int i = 0; i < image->width * image->height; i++) {
        unsigned char average = (image->pixels[i].red + image->pixels[i].green + image->pixels[i].blue) / 3;
        image->pixels[i].red = average;
        image->pixels[i].green = average;
        image->pixels[i].blue = average;
    }
}

void blur(Image* image) {
    Image* new_image = malloc(sizeof(Image));
    if (new_image == NULL) {
        return;
    }

    new_image->width = image->width;
    new_image->height = image->height;

    for (int i = 0; i < image->width * image->height; i++) {
        int x = i % image->width;
        int y = i / image->width;

        int sum_red = 0;
        int sum_green = 0;
        int sum_blue = 0;

        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                if (x + j < 0 || x + j >= image->width || y + k < 0 || y + k >= image->height) {
                    continue;
                }

                sum_red += image->pixels[(y + k) * image->width + (x + j)].red;
                sum_green += image->pixels[(y + k) * image->width + (x + j)].green;
                sum_blue += image->pixels[(y + k) * image->width + (x + j)].blue;
            }
        }

        new_image->pixels[i].red = sum_red / 9;
        new_image->pixels[i].green = sum_green / 9;
        new_image->pixels[i].blue = sum_blue / 9;
    }

    free(image);
    *image = *new_image;
    free(new_image);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <input_image> [<output_image>]\n", argv[0]);
        return 1;
    }

    Image* image = load_image(argv[1]);
    if (image == NULL) {
        printf("Error loading image: %s\n", argv[1]);
        return 1;
    }

    if (argc == 3) {
        save_image(image, argv[2]);
    } else {
        invert_colors(image);
        grayscale(image);
        blur(image);
        save_image(image, "output.bmp");
    }

    free(image);

    return 0;
}