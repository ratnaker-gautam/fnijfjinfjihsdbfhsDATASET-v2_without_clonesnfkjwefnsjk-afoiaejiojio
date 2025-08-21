//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    unsigned char *data;
    int width, height, channels;
} Image;

Image* load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return NULL;
    }

    // Read header
    char header[1024];
    if (fread(header, sizeof(char), 1024, fp) != 1024) {
        fprintf(stderr, "Error: could not read header from file %s\n", filename);
        fclose(fp);
        return NULL;
    }

    // Check if file is a valid BMP file
    if (strncmp(header, "BM", 2) != 0) {
        fprintf(stderr, "Error: file %s is not a valid BMP file\n", filename);
        fclose(fp);
        return NULL;
    }

    // Get image dimensions
    int width = *(int*)(header + 18);
    int height = *(int*)(header + 22);
    int channels = *(short*)(header + 28);

    // Read image data
    unsigned char *data = malloc(width * height * channels);
    if (!data) {
        fprintf(stderr, "Error: could not allocate memory for image data\n");
        fclose(fp);
        return NULL;
    }

    if (fread(data, sizeof(unsigned char), width * height * channels, fp) != width * height * channels) {
        fprintf(stderr, "Error: could not read image data from file %s\n", filename);
        free(data);
        fclose(fp);
        return NULL;
    }

    fclose(fp);

    // Create Image struct
    Image *image = malloc(sizeof(Image));
    if (!image) {
        fprintf(stderr, "Error: could not allocate memory for Image struct\n");
        free(data);
        return NULL;
    }

    image->data = data;
    image->width = width;
    image->height = height;
    image->channels = channels;

    return image;
}

void save_image(const char *filename, Image *image) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return;
    }

    // Write header
    char header[1024];
    memset(header, 0, 1024);
    memcpy(header, "BM", 2);
    *(int*)(header + 18) = image->width;
    *(int*)(header + 22) = image->height;
    *(short*)(header + 28) = image->channels;
    if (fwrite(header, sizeof(char), 1024, fp) != 1024) {
        fprintf(stderr, "Error: could not write header to file %s\n", filename);
        fclose(fp);
        return;
    }

    // Write image data
    if (fwrite(image->data, sizeof(unsigned char), image->width * image->height * image->channels, fp) != image->width * image->height * image->channels) {
        fprintf(stderr, "Error: could not write image data to file %s\n", filename);
        fclose(fp);
        return;
    }

    fclose(fp);
}

void flip_image(Image *image) {
    for (int i = 0; i < image->height / 2; i++) {
        for (int j = 0; j < image->width; j++) {
            for (int k = 0; k < image->channels; k++) {
                unsigned char tmp = image->data[i * image->width * image->channels + j * image->channels + k];
                image->data[i * image->width * image->channels + j * image->channels + k] = image->data[(image->height - i - 1) * image->width * image->channels + j * image->channels + k];
                image->data[(image->height - i - 1) * image->width * image->channels + j * image->channels + k] = tmp;
            }
        }
    }
}

void change_brightness_contrast(Image *image, float brightness, float contrast) {
    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width; j++) {
            for (int k = 0; k < image->channels; k++) {
                int value = image->data[i * image->width * image->channels + j * image->channels + k];
                value += brightness * 255;
                value *= contrast;
                if (value < 0) {
                    value = 0;
                } else if (value > 255) {
                    value = 255;
                }
                image->data[i * image->width * image->channels + j * image->channels + k] = value;
            }
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <input_image> <output_image> <flip> <brightness> <contrast>\n", argv[0]);
        return 1;
    }

    // Load image
    Image *image = load_image(argv[1]);
    if (!image) {
        return 1;
    }

    // Flip image
    if (strcmp(argv[3], "true") == 0) {
        flip_image(image);
    }

    // Change brightness and contrast
    float brightness = atof(argv[4]);
    float contrast = atof(argv[5]);
    change_brightness_contrast(image, brightness, contrast);

    // Save image
    save_image(argv[2], image);

    // Free image
    free(image->data);
    free(image);

    return 0;
}