//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 512
#define HEIGHT 512

struct Pixel {
    unsigned char r, g, b;
};

struct Image {
    struct Pixel *pixels;
    int width, height;
};

struct Image *create_image(int width, int height) {
    struct Image *image = malloc(sizeof(struct Image));
    if (!image) {
        return NULL;
    }

    image->pixels = malloc(sizeof(struct Pixel) * width * height);
    if (!image->pixels) {
        free(image);
        return NULL;
    }

    image->width = width;
    image->height = height;

    return image;
}

void destroy_image(struct Image *image) {
    free(image->pixels);
    free(image);
}

struct Pixel get_pixel(struct Image *image, int x, int y) {
    return image->pixels[y * image->width + x];
}

void set_pixel(struct Image *image, int x, int y, struct Pixel pixel) {
    image->pixels[y * image->width + x] = pixel;
}

void generate_noise(struct Image *image) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            struct Pixel pixel = {
                .r = rand() % 256,
                .g = rand() % 256,
                .b = rand() % 256
            };

            set_pixel(image, x, y, pixel);
        }
    }
}

void blur(struct Image *image) {
    struct Image *temp = create_image(image->width, image->height);
    if (!temp) {
        return;
    }

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            struct Pixel pixel = get_pixel(image, x, y);

            int sum_r = pixel.r;
            int sum_g = pixel.g;
            int sum_b = pixel.b;

            int count = 1;

            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (x + i >= 0 && x + i < image->width && y + j >= 0 && y + j < image->height) {
                        struct Pixel neighbor = get_pixel(image, x + i, y + j);

                        sum_r += neighbor.r;
                        sum_g += neighbor.g;
                        sum_b += neighbor.b;

                        count++;
                    }
                }
            }

            pixel.r = sum_r / count;
            pixel.g = sum_g / count;
            pixel.b = sum_b / count;

            set_pixel(temp, x, y, pixel);
        }
    }

    destroy_image(image);
    image = temp;
}

void save_image(struct Image *image, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        return;
    }

    fprintf(file, "P6\n");
    fprintf(file, "%d %d\n", image->width, image->height);
    fprintf(file, "255\n");

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            struct Pixel pixel = get_pixel(image, x, y);
            fwrite(&pixel.r, sizeof(unsigned char), 1, file);
            fwrite(&pixel.g, sizeof(unsigned char), 1, file);
            fwrite(&pixel.b, sizeof(unsigned char), 1, file);
        }
    }

    fclose(file);
}

int main() {
    srand(time(NULL));

    struct Image *image = create_image(WIDTH, HEIGHT);
    if (!image) {
        return EXIT_FAILURE;
    }

    generate_noise(image);
    blur(image);

    save_image(image, "output.ppm");

    destroy_image(image);

    return EXIT_SUCCESS;
}