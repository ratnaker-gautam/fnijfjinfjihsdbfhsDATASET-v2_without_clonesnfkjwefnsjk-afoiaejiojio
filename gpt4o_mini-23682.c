//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    uint8_t r, g, b;
} Pixel;

typedef struct {
    Pixel pixels[WIDTH][HEIGHT];
} Image;

void load_image(Image *img, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Unable to open image file");
        exit(EXIT_FAILURE);
    }
    fread(img->pixels, sizeof(Pixel), WIDTH * HEIGHT, file);
    fclose(file);
}

void save_image(const Image *img, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Unable to save image file");
        exit(EXIT_FAILURE);
    }
    fwrite(img->pixels, sizeof(Pixel), WIDTH * HEIGHT, file);
    fclose(file);
}

void display_image(const Image *img) {
    printf("Displaying image (in a post-apocalyptic way, imagine it vividly!)\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Pixel p = img->pixels[x][y];
            printf("RGB(%3d, %3d, %3d) ", p.r, p.g, p.b);
        }
        printf("\n");
    }
}

void invert_colors(Image *img) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Pixel *p = &img->pixels[x][y];
            p->r = 255 - p->r;
            p->g = 255 - p->g;
            p->b = 255 - p->b;
        }
    }
}

void add_noise(Image *img) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Pixel *p = &img->pixels[x][y];
            int noise = rand() % 50 - 25; // Noise range from -25 to 25
            p->r = (p->r + noise < 0) ? 0 : (p->r + noise > 255) ? 255 : p->r + noise;
            p->g = (p->g + noise < 0) ? 0 : (p->g + noise > 255) ? 255 : p->g + noise;
            p->b = (p->b + noise < 0) ? 0 : (p->b + noise > 255) ? 255 : p->b + noise;
        }
    }
}

void grayscale(Image *img) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Pixel *p = &img->pixels[x][y];
            uint8_t avg = (p->r + p->g + p->b) / 3;
            p->r = p->g = p->b = avg;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image_filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    srand(time(NULL));

    Image img;
    load_image(&img, argv[1]);

    display_image(&img);

    printf("Converting image to grayscale...\n");
    grayscale(&img);
    save_image(&img, "grayscale_image.bin");

    printf("Inverting colors...\n");
    invert_colors(&img);
    save_image(&img, "inverted_image.bin");

    printf("Adding noise to the image...\n");
    add_noise(&img);
    save_image(&img, "noisy_image.bin");

    printf("Your post-apocalyptic scene has been transformed, brave survivor.\n");
    return EXIT_SUCCESS;
}