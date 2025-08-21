//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *data;
    int width, height, channels;
} image_t;

image_t *load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return NULL;
    }

    char header[14];
    fread(header, sizeof(header), 1, fp);

    if (memcmp(header, "BM", 2) != 0) {
        fprintf(stderr, "Error: file %s is not a BMP image\n", filename);
        fclose(fp);
        return NULL;
    }

    unsigned int filesize, offset, dib_size, image_size;
    fread(&filesize, sizeof(filesize), 1, fp);
    fread(&offset, sizeof(offset), 1, fp);
    fread(&dib_size, sizeof(dib_size), 1, fp);
    fread(&image_size, sizeof(image_size), 1, fp);

    if (dib_size != 40) {
        fprintf(stderr, "Error: file %s has an invalid DIB header size\n", filename);
        fclose(fp);
        return NULL;
    }

    int width, height, planes, bits_per_pixel;
    fread(&width, sizeof(width), 1, fp);
    fread(&height, sizeof(height), 1, fp);
    fread(&planes, sizeof(planes), 1, fp);
    fread(&bits_per_pixel, sizeof(bits_per_pixel), 1, fp);

    if (planes != 1 || bits_per_pixel != 24) {
        fprintf(stderr, "Error: file %s has an invalid pixel format\n", filename);
        fclose(fp);
        return NULL;
    }

    fseek(fp, offset, SEEK_SET);

    image_t *image = malloc(sizeof(image_t));
    image->width = width;
    image->height = height;
    image->channels = 3;
    image->data = malloc(image_size);

    fread(image->data, image_size, 1, fp);
    fclose(fp);

    return image;
}

void save_image(const char *filename, image_t *image) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return;
    }

    char header[14] = {'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0};
    fwrite(header, sizeof(header), 1, fp);

    unsigned int filesize = image->width * image->height * image->channels + sizeof(header);
    fwrite(&filesize, sizeof(filesize), 1, fp);

    unsigned int offset = sizeof(header);
    fwrite(&offset, sizeof(offset), 1, fp);

    unsigned int dib_size = 40;
    fwrite(&dib_size, sizeof(dib_size), 1, fp);

    fwrite(&image->width, sizeof(image->width), 1, fp);
    fwrite(&image->height, sizeof(image->height), 1, fp);

    unsigned short planes = 1;
    fwrite(&planes, sizeof(planes), 1, fp);

    unsigned short bits_per_pixel = 24;
    fwrite(&bits_per_pixel, sizeof(bits_per_pixel), 1, fp);

    unsigned int compression = 0;
    fwrite(&compression, sizeof(compression), 1, fp);

    unsigned int image_size = image->width * image->height * image->channels;
    fwrite(&image_size, sizeof(image_size), 1, fp);

    unsigned int x_resolution = 2835;
    fwrite(&x_resolution, sizeof(x_resolution), 1, fp);

    unsigned int y_resolution = 2835;
    fwrite(&y_resolution, sizeof(y_resolution), 1, fp);

    unsigned int num_colors = 0;
    fwrite(&num_colors, sizeof(num_colors), 1, fp);

    unsigned int important_colors = 0;
    fwrite(&important_colors, sizeof(important_colors), 1, fp);

    fwrite(image->data, image_size, 1, fp);
    fclose(fp);
}

void flip_image(image_t *image) {
    for (int y = 0; y < image->height / 2; y++) {
        for (int x = 0; x < image->width; x++) {
            for (int c = 0; c < image->channels; c++) {
                unsigned char temp = image->data[(y * image->width + x) * image->channels + c];
                image->data[(y * image->width + x) * image->channels + c] = image->data[((image->height - y - 1) * image->width + x) * image->channels + c];
                image->data[((image->height - y - 1) * image->width + x) * image->channels + c] = temp;
            }
        }
    }
}

void adjust_brightness(image_t *image, int amount) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            for (int c = 0; c < image->channels; c++) {
                int value = image->data[(y * image->width + x) * image->channels + c] + amount;
                if (value < 0) {
                    value = 0;
                } else if (value > 255) {
                    value = 255;
                }
                image->data[(y * image->width + x) * image->channels + c] = value;
            }
        }
    }
}

void adjust_contrast(image_t *image, float factor) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            for (int c = 0; c < image->channels; c++) {
                int value = (image->data[(y * image->width + x) * image->channels + c] - 128) * factor + 128;
                if (value < 0) {
                    value = 0;
                } else if (value > 255) {
                    value = 255;
                }
                image->data[(y * image->width + x) * image->channels + c] = value;
            }
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input_image> <output_image>\n", argv[0]);
        return EXIT_FAILURE;
    }

    image_t *image = load_image(argv[1]);
    if (!image) {
        return EXIT_FAILURE;
    }

    flip_image(image);
    adjust_brightness(image, 50);
    adjust_contrast(image, 1.5);

    save_image(argv[2], image);
    free(image->data);
    free(image);

    return EXIT_SUCCESS;
}