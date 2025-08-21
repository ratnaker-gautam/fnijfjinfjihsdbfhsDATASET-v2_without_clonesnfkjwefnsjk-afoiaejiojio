//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define WIDTH 256
#define HEIGHT 256

typedef struct {
    uint8_t r, g, b;
} Pixel;

typedef struct {
    Pixel pixels[HEIGHT][WIDTH];
} Image;

// Function declarations
void load_image(Image *image, const char *filename);
void save_image(const Image *image, const char *filename);
void flip_image(Image *image);
void adjust_brightness(Image *image, int delta);
void adjust_contrast(Image *image, float factor);
void print_image_details(const Image *image);

int main(int argc, char *argv[]) {
    if (argc < 4) {
        printf("Usage: %s <input.ppm> <output.ppm> <operation>\n", argv[0]);
        printf("Operations: flip, brightness [delta], contrast [factor]\n");
        return 1;
    }

    Image image;
    load_image(&image, argv[1]);
    print_image_details(&image);

    if (strcmp(argv[3], "flip") == 0) {
        flip_image(&image);   
        save_image(&image, argv[2]);
    } 
    else if (strcmp(argv[3], "brightness") == 0) {
        int delta = atoi(argv[4]);
        adjust_brightness(&image, delta);
        save_image(&image, argv[2]);
    } 
    else if (strcmp(argv[3], "contrast") == 0) {
        float factor = atof(argv[4]);
        adjust_contrast(&image, factor);
        save_image(&image, argv[2]);
    } 
    else {
        printf("Unknown operation: %s\n", argv[3]);
        return 1;
    }

    return 0;
}

void load_image(Image *image, const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    fgetc(fp); // Skip P6
    fgetc(fp); // Ignore comments
    fgetc(fp); // Ignore dimensions
    fread(image->pixels, sizeof(Pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void save_image(const Image *image, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("Error saving file");
        exit(EXIT_FAILURE);
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image->pixels, sizeof(Pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void flip_image(Image *image) {
    Image temp = *image;
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            temp.pixels[y][x] = image->pixels[y][WIDTH - 1 - x];
        }
    }
    *image = temp; // Update current image to flipped image
}

void adjust_brightness(Image *image, int delta) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image->pixels[y][x].r = (uint8_t) fmin(fmax(image->pixels[y][x].r + delta, 0), 255);
            image->pixels[y][x].g = (uint8_t) fmin(fmax(image->pixels[y][x].g + delta, 0), 255);
            image->pixels[y][x].b = (uint8_t) fmin(fmax(image->pixels[y][x].b + delta, 0), 255);
        }
    }
}

void adjust_contrast(Image *image, float factor) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image->pixels[y][x].r = (uint8_t) fmin(fmax((image->pixels[y][x].r - 128) * factor + 128, 0), 255);
            image->pixels[y][x].g = (uint8_t) fmin(fmax((image->pixels[y][x].g - 128) * factor + 128, 0), 255);
            image->pixels[y][x].b = (uint8_t) fmin(fmax((image->pixels[y][x].b - 128) * factor + 128, 0), 255);
        }
    }
}

void print_image_details(const Image *image) {
    printf("Image details: %d x %d\n", WIDTH, HEIGHT);
}