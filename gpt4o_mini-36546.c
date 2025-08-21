//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char r, g, b;
} Pixel;

typedef struct {
    int width, height;
    Pixel *data;
} Image;

Image* loadImage(const char *filename) {
    Image *img = malloc(sizeof(Image));
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Cannot open file: %s\n", filename);
        free(img);
        return NULL;
    }

    fseek(file, 18, SEEK_SET);
    fread(&img->width, sizeof(int), 1, file);
    fread(&img->height, sizeof(int), 1, file);
    fseek(file, 54, SEEK_SET);

    img->data = malloc(sizeof(Pixel) * img->width * img->height);
    fread(img->data, sizeof(Pixel), img->width * img->height, file);
    
    fclose(file);
    return img;
}

void saveImage(const char *filename, Image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Cannot save file: %s\n", filename);
        return;
    }

    // Writing a simple BMP header
    unsigned char header[54] = {
        'B', 'M', // BM marker
        0, 0, 0, 0, // Size of the file (to be filled later)
        0, 0, 0, 0, // Reserved
        54, 0, 0, 0, // Offset to bitmap data
        40, 0, 0, 0, // Size of the info header
        0, 0, 0, 0, // Width (to be filled later)
        0, 0, 0, 0, // Height (to be filled later)
        1, 0, // Color planes
        24, 0, // Bits per pixel
        0, 0, 0, 0, // Compression
        0, 0, 0, 0, // Image size (can be zero for uncompressed)
        0x13, 0x0B, 0, 0, // Pixels per meter (2835)
        0x13, 0x0B, 0, 0, // Pixels per meter (2835)
        0, 0, 0, 0, // Total colors
        0, 0, 0, 0 // Important colors
    };

    int size = img->width * img->height * sizeof(Pixel) + sizeof(header);
    header[2] = (unsigned char)(size);
    header[3] = (unsigned char)(size >> 8);
    header[4] = (unsigned char)(size >> 16);
    header[5] = (unsigned char)(size >> 24);

    header[18] = (unsigned char)(img->width);
    header[19] = (unsigned char)(img->width >> 8);
    header[20] = (unsigned char)(img->width >> 16);
    header[21] = (unsigned char)(img->width >> 24);

    header[22] = (unsigned char)(img->height);
    header[23] = (unsigned char)(img->height >> 8);
    header[24] = (unsigned char)(img->height >> 16);
    header[25] = (unsigned char)(img->height >> 24);

    fwrite(header, sizeof(unsigned char), 54, file);
    fwrite(img->data, sizeof(Pixel), img->width * img->height, file);
    fclose(file);
}

void flipImage(Image *img) {
    int width = img->width;
    int height = img->height;
    Pixel *flippedData = malloc(sizeof(Pixel) * width * height);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            flippedData[y * width + (width - 1 - x)] = img->data[y * width + x];
        }
    }

    free(img->data);
    img->data = flippedData;
}

void changeBrightnessContrast(Image *img, int brightness, float contrast) {
    for (int i = 0; i < img->width * img->height; ++i) {
        img->data[i].r = fmin(fmax((img->data[i].r - 128) * contrast + 128 + brightness, 0), 255);
        img->data[i].g = fmin(fmax((img->data[i].g - 128) * contrast + 128 + brightness, 0), 255);
        img->data[i].b = fmin(fmax((img->data[i].b - 128) * contrast + 128 + brightness, 0), 255);
    }
}

void surrealismDance(Image *img) {
    // A playful approach to alter the pixel colors in a surrealist fashion
    for (int i = 0; i < img->width * img->height; i++) {
        img->data[i].r = (img->data[i].g + img->data[i].b) / 2;
        img->data[i].g = (img->data[i].r + img->data[i].b) / 2;
        img->data[i].b = (img->data[i].r + img->data[i].g) / 2;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 5) {
        fprintf(stderr, "Usage: %s <input.bmp> <output.bmp> <brightness> <contrast>\n", argv[0]);
        return 1;
    }

    Image *image = loadImage(argv[1]);
    if (!image) return 1;

    int brightness = atoi(argv[3]);
    float contrast = atof(argv[4]);

    flipImage(image);
    changeBrightnessContrast(image, brightness, contrast);
    surrealismDance(image);

    saveImage(argv[2], image);
    free(image->data);
    free(image);
    
    printf("The surreal journey of your image is complete!\n");
    
    return 0;
}