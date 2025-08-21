//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <assert.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024
#define BLOCK_SIZE 8
#define PIXEL_SCALE 1.0 / 255.0
#define THRESHOLD 0.1

typedef struct {
    int width;
    int height;
    int **data;
} Image;

Image *read_image(const char *filename) {
    FILE *fp = fopen(filename, "r");
    assert(fp!= NULL);

    int width, height;
    fscanf(fp, "%d %d\n", &width, &height);

    Image *image = malloc(sizeof(Image));
    image->width = width;
    image->height = height;
    image->data = malloc(height * sizeof(int *));
    for (int i = 0; i < height; i++) {
        image->data[i] = malloc(width * sizeof(int));
    }

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int pixel;
            fscanf(fp, "%d", &pixel);
            image->data[y][x] = pixel;
        }
    }

    fclose(fp);
    return image;
}

void write_image(const char *filename, Image *image) {
    FILE *fp = fopen(filename, "w");
    assert(fp!= NULL);

    fprintf(fp, "%d %d\n", image->width, image->height);

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            fprintf(fp, "%d ", image->data[y][x]);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}

void add_watermark(Image *image, const char *watermark_file) {
    Image *watermark = read_image(watermark_file);
    assert(watermark->width == image->width && watermark->height == image->height);

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            int watermark_pixel = watermark->data[y][x];
            int image_pixel = image->data[y][x] + (watermark_pixel * THRESHOLD);
            image->data[y][x] = image_pixel > 255? 255 : image_pixel;
        }
    }

    free_image(watermark);
}

void free_image(Image *image) {
    for (int y = 0; y < image->height; y++) {
        free(image->data[y]);
    }
    free(image->data);
    free(image);
}

int main(int argc, char **argv) {
    if (argc!= 4) {
        printf("Usage: %s input_image watermark_image output_image\n", argv[0]);
        return 1;
    }

    Image *input_image = read_image(argv[1]);
    Image *watermark_image = read_image(argv[2]);
    add_watermark(input_image, argv[2]);
    write_image(argv[3], input_image);

    free_image(input_image);
    free_image(watermark_image);

    return 0;
}