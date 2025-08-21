//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: modular
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int width;
    int height;
    int max_color_value;
    unsigned char *data;
} Image;

Image* read_ppm(const char *filename);
void write_ppm(const char *filename, Image *img);
Image* flip_image(Image *img);
Image* adjust_brightness_contrast(Image *img, int brightness, float contrast);
void free_image(Image *img);

int main(int argc, char *argv[]) {
    if (argc < 5) {
        fprintf(stderr, "Usage: %s <input.ppm> <output_flipped.ppm> <output_bright_contrast.ppm> <brightness> <contrast>\n", argv[0]);
        return 1;
    }

    const char *input_file = argv[1];
    const char *flipped_file = argv[2];
    const char *bright_contrast_file = argv[3];
    int brightness = atoi(argv[4]);
    float contrast = atof(argv[5]);

    Image *img = read_ppm(input_file);
    if (!img) {
        fprintf(stderr, "Failed to read the image.\n");
        return 1;
    }

    Image *flipped_img = flip_image(img);
    write_ppm(flipped_file, flipped_img);
    free_image(flipped_img);

    Image *adjusted_img = adjust_brightness_contrast(img, brightness, contrast);
    write_ppm(bright_contrast_file, adjusted_img);
    free_image(adjusted_img);

    free_image(img);
    return 0;
}

Image* read_ppm(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Unable to open file");
        return NULL;
    }

    Image *img = (Image *)malloc(sizeof(Image));
    fscanf(file, "P3\n%d %d\n%d\n", &(img->width), &(img->height), &(img->max_color_value));

    img->data = (unsigned char *)malloc(img->width * img->height * 3);
    for (int i = 0; i < img->width * img->height * 3; i++) {
        fscanf(file, "%hhu", &(img->data[i]));
    }

    fclose(file);
    return img;
}

void write_ppm(const char *filename, Image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Unable to open file");
        return;
    }

    fprintf(file, "P3\n%d %d\n%d\n", img->width, img->height, img->max_color_value);
    for (int i = 0; i < img->width * img->height * 3; i++) {
        fprintf(file, "%d ", img->data[i]);
    }

    fclose(file);
}

Image* flip_image(Image *img) {
    Image *flipped = (Image *)malloc(sizeof(Image));
    flipped->width = img->width;
    flipped->height = img->height;
    flipped->max_color_value = img->max_color_value;
    flipped->data = (unsigned char *)malloc(img->width * img->height * 3);

    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            int original_index = (y * img->width + x) * 3;
            int flipped_index = (y * img->width + (img->width - 1 - x)) * 3;
            flipped->data[flipped_index] = img->data[original_index];
            flipped->data[flipped_index + 1] = img->data[original_index + 1];
            flipped->data[flipped_index + 2] = img->data[original_index + 2];
        }
    }

    return flipped;
}

Image* adjust_brightness_contrast(Image *img, int brightness, float contrast) {
    Image *adjusted = (Image *)malloc(sizeof(Image));
    adjusted->width = img->width;
    adjusted->height = img->height;
    adjusted->max_color_value = img->max_color_value;
    adjusted->data = (unsigned char *)malloc(img->width * img->height * 3);

    for (int i = 0; i < img->width * img->height * 3; i++) {
        int value = img->data[i];
        value = value + brightness;
        value = (int)((contrast * (value - 128)) + 128);
        adjusted->data[i] = (value < 0) ? 0 : (value > img->max_color_value) ? img->max_color_value : value;
    }

    return adjusted;
}

void free_image(Image *img) {
    if (img) {
        free(img->data);
        free(img);
    }
}