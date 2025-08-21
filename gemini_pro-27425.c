//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 1000
#define MAX_HEIGHT 1000

typedef struct {
    unsigned char r, g, b;
} Pixel;

typedef struct {
    int width, height;
    Pixel pixels[MAX_HEIGHT][MAX_WIDTH];
} Image;

void load_image(Image *image, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: could not open file '%s'\n", filename);
        exit(1);
    }

    fscanf(file, "P3\n%d %d\n255\n", &image->width, &image->height);

    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width; j++) {
            fscanf(file, "%hhu %hhu %hhu\n", &image->pixels[i][j].r, &image->pixels[i][j].g, &image->pixels[i][j].b);
        }
    }

    fclose(file);
}

void save_image(Image *image, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error: could not open file '%s'\n", filename);
        exit(1);
    }

    fprintf(file, "P3\n%d %d\n255\n", image->width, image->height);

    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width; j++) {
            fprintf(file, "%hhu %hhu %hhu\n", image->pixels[i][j].r, image->pixels[i][j].g, image->pixels[i][j].b);
        }
    }

    fclose(file);
}

void grayscale(Image *image) {
    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width; j++) {
            unsigned char gray = (image->pixels[i][j].r + image->pixels[i][j].g + image->pixels[i][j].b) / 3;
            image->pixels[i][j].r = gray;
            image->pixels[i][j].g = gray;
            image->pixels[i][j].b = gray;
        }
    }
}

void invert(Image *image) {
    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width; j++) {
            image->pixels[i][j].r = 255 - image->pixels[i][j].r;
            image->pixels[i][j].g = 255 - image->pixels[i][j].g;
            image->pixels[i][j].b = 255 - image->pixels[i][j].b;
        }
    }
}

void flip_horizontally(Image *image) {
    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width / 2; j++) {
            Pixel temp = image->pixels[i][j];
            image->pixels[i][j] = image->pixels[i][image->width - 1 - j];
            image->pixels[i][image->width - 1 - j] = temp;
        }
    }
}

void flip_vertically(Image *image) {
    for (int i = 0; i < image->height / 2; i++) {
        for (int j = 0; j < image->width; j++) {
            Pixel temp = image->pixels[i][j];
            image->pixels[i][j] = image->pixels[image->height - 1 - i][j];
            image->pixels[image->height - 1 - i][j] = temp;
        }
    }
}

void rotate_left(Image *image) {
    Image temp;
    temp.width = image->height;
    temp.height = image->width;

    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width; j++) {
            temp.pixels[j][image->height - 1 - i] = image->pixels[i][j];
        }
    }

    *image = temp;
}

void rotate_right(Image *image) {
    Image temp;
    temp.width = image->height;
    temp.height = image->width;

    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width; j++) {
            temp.pixels[image->width - 1 - j][i] = image->pixels[i][j];
        }
    }

    *image = temp;
}

void crop(Image *image, int x, int y, int width, int height) {
    Image temp;
    temp.width = width;
    temp.height = height;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            temp.pixels[i][j] = image->pixels[y + i][x + j];
        }
    }

    *image = temp;
}

void resize(Image *image, int new_width, int new_height) {
    Image temp;
    temp.width = new_width;
    temp.height = new_height;

    for (int i = 0; i < new_height; i++) {
        for (int j = 0; j < new_width; j++) {
            temp.pixels[i][j].r = image->pixels[i * image->height / new_height][j * image->width / new_width].r;
            temp.pixels[i][j].g = image->pixels[i * image->height / new_height][j * image->width / new_width].g;
            temp.pixels[i][j].b = image->pixels[i * image->height / new_height][j * image->width / new_width].b;
        }
    }

    *image = temp;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input_image> <output_image>\n", argv[0]);
        exit(1);
    }

    Image image;
    load_image(&image, argv[1]);

    // Apply transformations here

    save_image(&image, argv[2]);

    return 0;
}