//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_WIDTH  1024
#define MAX_HEIGHT 1024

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

Image* read_image(const char* filename) {
    FILE* fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Could not open file");
        return NULL;
    }

    Image* image = malloc(sizeof(Image));
    if (image == NULL) {
        perror("Could not allocate memory for image");
        fclose(fp);
        return NULL;
    }

    fread(&image->width, sizeof(int), 1, fp);
    fread(&image->height, sizeof(int), 1, fp);

    fread(image->pixels, sizeof(Pixel), image->width * image->height, fp);

    fclose(fp);

    return image;
}

void write_image(const char* filename, const Image* image) {
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Could not open file");
        return;
    }

    fwrite(&image->width, sizeof(int), 1, fp);
    fwrite(&image->height, sizeof(int), 1, fp);

    fwrite(image->pixels, sizeof(Pixel), image->width * image->height, fp);

    fclose(fp);
}

void flip_image_horizontally(Image* image) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width / 2; x++) {
            Pixel temp = image->pixels[y * image->width + x];
            image->pixels[y * image->width + x] = image->pixels[y * image->width + image->width - 1 - x];
            image->pixels[y * image->width + image->width - 1 - x] = temp;
        }
    }
}

void flip_image_vertically(Image* image) {
    for (int y = 0; y < image->height / 2; y++) {
        for (int x = 0; x < image->width; x++) {
            Pixel temp = image->pixels[y * image->width + x];
            image->pixels[y * image->width + x] = image->pixels[(image->height - 1 - y) * image->width + x];
            image->pixels[(image->height - 1 - y) * image->width + x] = temp;
        }
    }
}

void change_image_brightness(Image* image, double brightness) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            Pixel* pixel = &image->pixels[y * image->width + x];
            pixel->red = (unsigned char) round(pixel->red * brightness);
            pixel->green = (unsigned char) round(pixel->green * brightness);
            pixel->blue = (unsigned char) round(pixel->blue * brightness);
        }
    }
}

void change_image_contrast(Image* image, double contrast) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            Pixel* pixel = &image->pixels[y * image->width + x];
            pixel->red = (unsigned char) round((pixel->red - 128) * contrast + 128);
            pixel->green = (unsigned char) round((pixel->green - 128) * contrast + 128);
            pixel->blue = (unsigned char) round((pixel->blue - 128) * contrast + 128);
        }
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <input_image.ppm> [flip_h|flip_v|brightness <value>|contrast <value>] [output_image.ppm]\n", argv[0]);
        return 1;
    }

    const char* input_filename = argv[1];
    Image* image = read_image(input_filename);
    if (image == NULL) {
        return 1;
    }

    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "flip_h") == 0) {
            flip_image_horizontally(image);
        } else if (strcmp(argv[i], "flip_v") == 0) {
            flip_image_vertically(image);
        } else if (strcmp(argv[i], "brightness") == 0) {
            if (i + 1 < argc) {
                double brightness = atof(argv[i + 1]);
                change_image_brightness(image, brightness);
                i++;
            }
        } else if (strcmp(argv[i], "contrast") == 0) {
            if (i + 1 < argc) {
                double contrast = atof(argv[i + 1]);
                change_image_contrast(image, contrast);
                i++;
            }
        }
    }

    const char* output_filename = "output.ppm";
    if (argc >= 4) {
        output_filename = argv[3];
    }

    write_image(output_filename, image);

    free(image);

    return 0;
}