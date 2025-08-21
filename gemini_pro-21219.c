//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned char *data;
    int width;
    int height;
    int channels;
} Image;

Image *read_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        return NULL;
    }

    unsigned char header[54];
    if (fread(header, 1, 54, fp) != 54) {
        fclose(fp);
        return NULL;
    }

    if (header[0] != 'B' || header[1] != 'M') {
        fclose(fp);
        return NULL;
    }

    int width = *(int *)&header[18];
    int height = *(int *)&header[22];
    int channels = 3;

    Image *image = malloc(sizeof(Image));
    if (image == NULL) {
        fclose(fp);
        return NULL;
    }

    image->data = malloc(width * height * channels);
    if (image->data == NULL) {
        fclose(fp);
        free(image);
        return NULL;
    }

    if (fread(image->data, 1, width * height * channels, fp) != width * height * channels) {
        fclose(fp);
        free(image->data);
        free(image);
        return NULL;
    }

    fclose(fp);
    image->width = width;
    image->height = height;
    image->channels = channels;
    return image;
}

void write_image(const Image *image, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        return;
    }

    unsigned char header[54] = {0};
    header[0] = 'B';
    header[1] = 'M';
    *(int *)&header[2] = 54 + image->width * image->height * image->channels;
    *(int *)&header[10] = 54;
    *(int *)&header[14] = 40;
    *(int *)&header[18] = image->width;
    *(int *)&header[22] = image->height;
    *(int *)&header[26] = 1;
    *(int *)&header[28] = image->channels * 8;
    *(int *)&header[34] = 0;
    *(int *)&header[38] = image->width * image->height * image->channels;

    if (fwrite(header, 1, 54, fp) != 54) {
        fclose(fp);
        return;
    }

    if (fwrite(image->data, 1, image->width * image->height * image->channels, fp) != image->width * image->height * image->channels) {
        fclose(fp);
        return;
    }

    fclose(fp);
}

void flip_image(Image *image) {
    for (int i = 0; i < image->height / 2; i++) {
        for (int j = 0; j < image->width; j++) {
            for (int c = 0; c < image->channels; c++) {
                unsigned char temp = image->data[(i * image->width + j) * image->channels + c];
                image->data[(i * image->width + j) * image->channels + c] = image->data[((image->height - i - 1) * image->width + j) * image->channels + c];
                image->data[((image->height - i - 1) * image->width + j) * image->channels + c] = temp;
            }
        }
    }
}

void change_brightness_contrast(Image *image, double brightness, double contrast) {
    for (int i = 0; i < image->height * image->width * image->channels; i++) {
        image->data[i] = (image->data[i] - 128) * contrast + 128 + brightness;
    }
}

int main() {
    Image *image = read_image("input.bmp");
    if (image == NULL) {
        printf("Error: could not read image\n");
        return 1;
    }

    flip_image(image);
    change_brightness_contrast(image, 10, 1.5);
    write_image(image, "output.bmp");
    free(image->data);
    free(image);
    return 0;
}