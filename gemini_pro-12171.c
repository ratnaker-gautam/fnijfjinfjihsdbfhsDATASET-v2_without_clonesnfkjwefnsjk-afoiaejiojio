//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int width;
    int height;
    char *data;
} Image;

Image *new_image(int width, int height) {
    Image *image = malloc(sizeof(Image));
    image->width = width;
    image->height = height;
    image->data = malloc(width * height);
    return image;
}

void free_image(Image *image) {
    free(image->data);
    free(image);
}

void load_image(Image *image, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        exit(1);
    }

    fread(image->data, 1, image->width * image->height, file);
    fclose(file);
}

void save_image(Image *image, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Error opening file");
        exit(1);
    }

    fwrite(image->data, 1, image->width * image->height, file);
    fclose(file);
}

void invert_image(Image *image) {
    for (int i = 0; i < image->width * image->height; i++) {
        image->data[i] = ~image->data[i];
    }
}

void threshold_image(Image *image, int threshold) {
    for (int i = 0; i < image->width * image->height; i++) {
        image->data[i] = (image->data[i] > threshold) ? 0xFF : 0x00;
    }
}

void dither_image(Image *image) {
    int error[image->width][image->height];

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            error[x][y] = 0;
        }
    }

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            int old_pixel = image->data[y * image->width + x];
            int new_pixel = (old_pixel > 127) ? 0xFF : 0x00;
            image->data[y * image->width + x] = new_pixel;

            int error_amount = (old_pixel - new_pixel) / 16;

            error[x + 1][y] += error_amount * 7;
            error[x - 1][y + 1] += error_amount * 3;
            error[x][y + 1] += error_amount * 5;
            error[x + 1][y + 1] += error_amount * 1;
        }
    }
}

void print_image(Image *image) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            printf("%02X ", image->data[y * image->width + x]);
        }
        printf("\n");
    }
}

int main() {
    Image *image = new_image(128, 128);
    load_image(image, "image.bmp");

    invert_image(image);
    threshold_image(image, 127);
    dither_image(image);

    print_image(image);
    save_image(image, "output.bmp");

    free_image(image);
    return 0;
}