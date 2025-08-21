//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *data;
    int width, height, channels;
} Image;

Image *load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("fopen");
        return NULL;
    }

    char header[54];
    if (fread(header, 1, 54, fp) != 54) {
        perror("fread");
        fclose(fp);
        return NULL;
    }

    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Not a BMP file\n");
        fclose(fp);
        return NULL;
    }

    int offset = *(int *)&header[10];
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];
    int channels = 3;

    Image *image = malloc(sizeof(Image));
    if (!image) {
        perror("malloc");
        fclose(fp);
        return NULL;
    }

    image->data = malloc(width * height * channels);
    if (!image->data) {
        perror("malloc");
        free(image);
        fclose(fp);
        return NULL;
    }

    fseek(fp, offset, SEEK_SET);
    if (fread(image->data, 1, width * height * channels, fp) != width * height * channels) {
        perror("fread");
        free(image->data);
        free(image);
        fclose(fp);
        return NULL;
    }

    image->width = width;
    image->height = height;
    image->channels = channels;

    fclose(fp);
    return image;
}

void free_image(Image *image) {
    free(image->data);
    free(image);
}

void flip_image_horizontally(Image *image) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width / 2; x++) {
            unsigned char temp = image->data[y * image->width * image->channels + x * image->channels];
            image->data[y * image->width * image->channels + x * image->channels] = image->data[y * image->width * image->channels + (image->width - x - 1) * image->channels];
            image->data[y * image->width * image->channels + (image->width - x - 1) * image->channels] = temp;
        }
    }
}

void flip_image_vertically(Image *image) {
    for (int y = 0; y < image->height / 2; y++) {
        for (int x = 0; x < image->width; x++) {
            unsigned char temp = image->data[y * image->width * image->channels + x * image->channels];
            image->data[y * image->width * image->channels + x * image->channels] = image->data[(image->height - y - 1) * image->width * image->channels + x * image->channels];
            image->data[(image->height - y - 1) * image->width * image->channels + x * image->channels] = temp;
        }
    }
}

void change_brightness(Image *image, int brightness) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            for (int c = 0; c < image->channels; c++) {
                int value = image->data[y * image->width * image->channels + x * image->channels + c] + brightness;
                if (value < 0) {
                    value = 0;
                } else if (value > 255) {
                    value = 255;
                }
                image->data[y * image->width * image->channels + x * image->channels + c] = value;
            }
        }
    }
}

void change_contrast(Image *image, float contrast) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            for (int c = 0; c < image->channels; c++) {
                int value = (image->data[y * image->width * image->channels + x * image->channels + c] - 128) * contrast + 128;
                if (value < 0) {
                    value = 0;
                } else if (value > 255) {
                    value = 255;
                }
                image->data[y * image->width * image->channels + x * image->channels + c] = value;
            }
        }
    }
}

void save_image(const char *filename, Image *image) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("fopen");
        return;
    }

    char header[54] = {
        'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0, 40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    };

    *(int *)&header[2] = 54 + image->width * image->height * image->channels;
    *(int *)&header[18] = image->width;
    *(int *)&header[22] = image->height;
    *(int *)&header[28] = image->width * image->height * image->channels;

    fwrite(header, 1, 54, fp);
    fwrite(image->data, 1, image->width * image->height * image->channels, fp);

    fclose(fp);
}

int main(int argc, char **argv) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <input> <output> <flip> <brightness>\n", argv[0]);
        return 1;
    }

    Image *image = load_image(argv[1]);
    if (!image) {
        return 1;
    }

    int flip = atoi(argv[3]);
    if (flip) {
        flip_image_horizontally(image);
        flip_image_vertically(image);
    }

    int brightness = atoi(argv[4]);
    change_brightness(image, brightness);

    save_image(argv[2], image);
    free_image(image);

    return 0;
}