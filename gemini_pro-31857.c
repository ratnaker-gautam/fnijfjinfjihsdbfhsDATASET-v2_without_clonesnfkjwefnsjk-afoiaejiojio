//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *data;
    int width;
    int height;
    int channels;
} Image;

Image *readImage(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return NULL;
    }

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);

    unsigned char *data = malloc(size);
    if (!data) {
        fprintf(stderr, "Error allocating memory for image data\n");
        fclose(fp);
        return NULL;
    }

    fread(data, 1, size, fp);
    fclose(fp);

    Image *image = malloc(sizeof(Image));
    if (!image) {
        fprintf(stderr, "Error allocating memory for image struct\n");
        free(data);
        return NULL;
    }

    image->data = data;
    image->width = 0;
    image->height = 0;
    image->channels = 0;

    return image;
}

void writeImage(const Image *image, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return;
    }

    fwrite(image->data, 1, image->width * image->height * image->channels, fp);
    fclose(fp);
}

void invertColors(Image *image) {
    for (int i = 0; i < image->width * image->height * image->channels; i++) {
        image->data[i] = 255 - image->data[i];
    }
}

void grayscale(Image *image) {
    for (int i = 0; i < image->width * image->height; i++) {
        unsigned char gray = (image->data[i * 3] + image->data[i * 3 + 1] + image->data[i * 3 + 2]) / 3;
        image->data[i * 3] = gray;
        image->data[i * 3 + 1] = gray;
        image->data[i * 3 + 2] = gray;
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input image> <output image>\n", argv[0]);
        return 1;
    }

    Image *image = readImage(argv[1]);
    if (!image) {
        fprintf(stderr, "Error reading image %s\n", argv[1]);
        return 1;
    }

    invertColors(image);
    grayscale(image);

    writeImage(image, argv[2]);

    free(image->data);
    free(image);

    return 0;
}