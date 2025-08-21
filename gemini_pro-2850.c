//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <complex.h>

typedef struct _Image {
    int width;
    int height;
    unsigned char *data;
} Image;

typedef struct _Watermark {
    int width;
    int height;
    unsigned char *data;
} Watermark;

Image *readImage(char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return NULL;
    }

    Image *image = malloc(sizeof(Image));
    if (!image) {
        fprintf(stderr, "Error: could not allocate memory for image\n");
        fclose(file);
        return NULL;
    }

    fread(&image->width, sizeof(int), 1, file);
    fread(&image->height, sizeof(int), 1, file);
    image->data = malloc(image->width * image->height * sizeof(unsigned char));
    if (!image->data) {
        fprintf(stderr, "Error: could not allocate memory for image data\n");
        fclose(file);
        free(image);
        return NULL;
    }

    fread(image->data, sizeof(unsigned char), image->width * image->height, file);
    fclose(file);

    return image;
}

void writeImage(Image *image, char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return;
    }

    fwrite(&image->width, sizeof(int), 1, file);
    fwrite(&image->height, sizeof(int), 1, file);
    fwrite(image->data, sizeof(unsigned char), image->width * image->height, file);
    fclose(file);
}

Watermark *readWatermark(char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return NULL;
    }

    Watermark *watermark = malloc(sizeof(Watermark));
    if (!watermark) {
        fprintf(stderr, "Error: could not allocate memory for watermark\n");
        fclose(file);
        return NULL;
    }

    fread(&watermark->width, sizeof(int), 1, file);
    fread(&watermark->height, sizeof(int), 1, file);
    watermark->data = malloc(watermark->width * watermark->height * sizeof(unsigned char));
    if (!watermark->data) {
        fprintf(stderr, "Error: could not allocate memory for watermark data\n");
        fclose(file);
        free(watermark);
        return NULL;
    }

    fread(watermark->data, sizeof(unsigned char), watermark->width * watermark->height, file);
    fclose(file);

    return watermark;
}

void writeWatermark(Watermark *watermark, char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return;
    }

    fwrite(&watermark->width, sizeof(int), 1, file);
    fwrite(&watermark->height, sizeof(int), 1, file);
    fwrite(watermark->data, sizeof(unsigned char), watermark->width * watermark->height, file);
    fclose(file);
}

Image *watermarkImage(Image *image, Watermark *watermark) {
    if (image->width < watermark->width || image->height < watermark->height) {
        fprintf(stderr, "Error: watermark is too large for image\n");
        return NULL;
    }

    Image *watermarkedImage = malloc(sizeof(Image));
    if (!watermarkedImage) {
        fprintf(stderr, "Error: could not allocate memory for watermarked image\n");
        return NULL;
    }

    watermarkedImage->width = image->width;
    watermarkedImage->height = image->height;
    watermarkedImage->data = malloc(image->width * image->height * sizeof(unsigned char));
    if (!watermarkedImage->data) {
        fprintf(stderr, "Error: could not allocate memory for watermarked image data\n");
        free(watermarkedImage);
        return NULL;
    }

    for (int i = 0; i < image->width; i++) {
        for (int j = 0; j < image->height; j++) {
            watermarkedImage->data[i * image->width + j] = image->data[i * image->width + j] + watermark->data[i * watermark->width + j];
        }
    }

    return watermarkedImage;
}

Watermark *extractWatermark(Image *image, Watermark *watermark) {
    if (image->width < watermark->width || image->height < watermark->height) {
        fprintf(stderr, "Error: watermark is too large for image\n");
        return NULL;
    }

    Watermark *extractedWatermark = malloc(sizeof(Watermark));
    if (!extractedWatermark) {
        fprintf(stderr, "Error: could not allocate memory for extracted watermark\n");
        return NULL;
    }

    extractedWatermark->width = watermark->width;
    extractedWatermark->height = watermark->height;
    extractedWatermark->data = malloc(watermark->width * watermark->height * sizeof(unsigned char));
    if (!extractedWatermark->data) {
        fprintf(stderr, "Error: could not allocate memory for extracted watermark data\n");
        free(extractedWatermark);
        return NULL;
    }

    for (int i = 0; i < watermark->width; i++) {
        for (int j = 0; j < watermark->height; j++) {
            extractedWatermark->data[i * watermark->width + j] = image->data[i * image->width + j] - watermark->data[i * watermark->width + j];
        }
    }

    return extractedWatermark;
}

int main(int argc, char **argv) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <image file> <watermark file> <watermarked image file> <extracted watermark file>\n", argv[0]);
        return 1;
    }

    Image *image = readImage(argv[1]);
    if (!image) {
        return 1;
    }

    Watermark *watermark = readWatermark(argv[2]);
    if (!watermark) {
        free(image);
        return 1;
    }

    Image *watermarkedImage = watermarkImage(image, watermark);
    if (!watermarkedImage) {
        free(image);
        free(watermark);
        return 1;
    }

    writeImage(watermarkedImage, argv[3]);

    Watermark *extractedWatermark = extractWatermark(watermarkedImage, watermark);
    if (!extractedWatermark) {
        free(image);
        free(watermark);
        free(watermarkedImage);
        return 1;
    }

    writeWatermark(extractedWatermark, argv[4]);

    free(image);
    free(watermark);
    free(watermarkedImage);
    free(extractedWatermark);

    return 0;
}