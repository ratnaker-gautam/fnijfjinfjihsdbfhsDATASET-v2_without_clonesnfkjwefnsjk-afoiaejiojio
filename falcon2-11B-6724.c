//Falcon2-11B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IMAGE_SIZE 512

typedef struct {
    int width;
    int height;
    int depth;
    unsigned char *data;
} Image;

void read_image(const char *filename, Image *image) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    image->data = (unsigned char *)malloc(file_size);
    if (!image->data) {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    fread(image->data, 1, file_size, file);

    image->width = (int)file_size / image->depth / image->height;
    image->height = (int)file_size / image->depth;
    image->depth = (int)file_size / image->width;

    fclose(file);
}

void write_image(const char *filename, Image *image) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    fwrite(image->data, 1, image->width * image->height * image->depth, file);
    fclose(file);
}

void flip_image(Image *image) {
    int width = image->width;
    int height = image->height;
    int depth = image->depth;

    unsigned char *data = image->data;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            unsigned char *row = &data[y * width * depth + x * depth];
            unsigned char *col = &data[(height - 1 - y) * width * depth + x * depth];

            for (int z = 0; z < depth; z++) {
                data[z * width * height + x * height + y] = col[z * width * height + x * height + y];
                data[(z + 1) * width * height + x * height + y] = row[z * width * height + x * height + y];
            }
        }
    }

    free(image->data);
    image->data = NULL;

    image->width = width;
    image->height = height;
    image->depth = depth;
}

void adjust_brightness_contrast(Image *image, float brightness, float contrast) {
    int width = image->width;
    int height = image->height;
    int depth = image->depth;

    unsigned char *data = image->data;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            unsigned char *row = &data[y * width * depth + x * depth];
            unsigned char *col = &data[(y + 1) * width * depth + x * depth];

            for (int z = 0; z < depth; z++) {
                unsigned char value = row[z * width + x];

                float new_value = (value - (unsigned char)(128 * (1 - contrast))) + brightness;
                new_value = new_value > 255? 255 : new_value;
                new_value = new_value < 0? 0 : new_value;

                col[z * width + x] = (unsigned char)new_value;
                row[z * width + x] = (unsigned char)new_value;
            }
        }
    }

    free(image->data);
    image->data = NULL;

    image->width = width;
    image->height = height;
    image->depth = depth;
}

int main() {
    const char *input_filename = "input.jpg";
    const char *output_filename = "output.jpg";

    Image input_image;
    read_image(input_filename, &input_image);

    Image output_image;
    flip_image(&output_image);
    write_image(output_filename, &output_image);

    float brightness = 1.0;
    float contrast = 1.0;
    adjust_brightness_contrast(&input_image, brightness, contrast);
    write_image(output_filename, &input_image);

    return 0;
}