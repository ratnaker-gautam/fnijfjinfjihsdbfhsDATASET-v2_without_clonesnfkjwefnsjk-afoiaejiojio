//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 800
#define MAX_HEIGHT 800

typedef struct {
    unsigned char r, g, b;
} Pixel;

typedef struct {
    int width, height;
    Pixel pixels[MAX_HEIGHT][MAX_WIDTH];
} Image;

// Function prototypes
Image load_image(const char *filename);
void save_image(const char *filename, Image img);
void flip_image_vertically(Image *img);
void adjust_brightness(Image *img, int change);
void adjust_contrast(Image *img, float factor);
void print_image_info(Image img);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <image_file>\n", argv[0]);
        return 1;
    }

    Image img = load_image(argv[1]);
    print_image_info(img);
    
    flip_image_vertically(&img);
    save_image("flipped_image.ppm", img);

    adjust_brightness(&img, 50); // Increase brightness
    save_image("brightened_image.ppm", img);

    adjust_contrast(&img, 1.5); // Increase contrast
    save_image("contrast_adjusted_image.ppm", img);

    printf("Processing completed. Check the output files.\n");
    return 0;
}

Image load_image(const char *filename) {
    Image img;
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Could not open file");
        exit(1);
    }

    // Basic PPM image loading (P6 format)
    fscanf(file, "P6\n%d %d\n255\n", &img.width, &img.height);
    fread(img.pixels, sizeof(Pixel), img.width * img.height, file);
    fclose(file);
    return img;
}

void save_image(const char *filename, Image img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Could not open file to save");
        exit(1);
    }

    fprintf(file, "P6\n%d %d\n255\n", img.width, img.height);
    fwrite(img.pixels, sizeof(Pixel), img.width * img.height, file);
    fclose(file);
}

void flip_image_vertically(Image *img) {
    for (int i = 0; i < img->height / 2; i++) {
        for (int j = 0; j < img->width; j++) {
            Pixel temp = img->pixels[i][j];
            img->pixels[i][j] = img->pixels[img->height - i - 1][j];
            img->pixels[img->height - i - 1][j] = temp;
        }
    }
}

void adjust_brightness(Image *img, int change) {
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            img->pixels[i][j].r = (unsigned char) fmin(fmax(img->pixels[i][j].r + change, 0), 255);
            img->pixels[i][j].g = (unsigned char) fmin(fmax(img->pixels[i][j].g + change, 0), 255);
            img->pixels[i][j].b = (unsigned char) fmin(fmax(img->pixels[i][j].b + change, 0), 255);
        }
    }
}

void adjust_contrast(Image *img, float factor) {
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            img->pixels[i][j].r = (unsigned char) fmin(fmax((img->pixels[i][j].r - 128) * factor + 128, 0), 255);
            img->pixels[i][j].g = (unsigned char) fmin(fmax((img->pixels[i][j].g - 128) * factor + 128, 0), 255);
            img->pixels[i][j].b = (unsigned char) fmin(fmax((img->pixels[i][j].b - 128) * factor + 128, 0), 255);
        }
    }
}

void print_image_info(Image img) {
    printf("Image width: %d, height: %d\n", img.width, img.height);
}