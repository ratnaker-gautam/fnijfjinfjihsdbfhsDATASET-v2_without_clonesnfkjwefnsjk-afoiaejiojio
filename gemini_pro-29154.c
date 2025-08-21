//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>


typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

Image *load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("fopen");
        return NULL;
    }

    // Read the header
    char header[2];
    if (fread(header, sizeof(header), 1, fp) != 1) {
        perror("fread");
        fclose(fp);
        return NULL;
    }

    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Invalid BMP file\n");
        fclose(fp);
        return NULL;
    }

    // Read the file size
    int filesize;
    if (fread(&filesize, sizeof(filesize), 1, fp) != 1) {
        perror("fread");
        fclose(fp);
        return NULL;
    }

    // Read the offset to the pixel data
    int offset;
    if (fread(&offset, sizeof(offset), 1, fp) != 1) {
        perror("fread");
        fclose(fp);
        return NULL;
    }

    // Read the width and height of the image
    int width;
    int height;
    if (fread(&width, sizeof(width), 1, fp) != 1) {
        perror("fread");
        fclose(fp);
        return NULL;
    }
    if (fread(&height, sizeof(height), 1, fp) != 1) {
        perror("fread");
        fclose(fp);
        return NULL;
    }

    // Read the pixel data
    unsigned char *data = malloc(width * height * 3);
    if (!data) {
        perror("malloc");
        fclose(fp);
        return NULL;
    }
    if (fread(data, width * height * 3, 1, fp) != 1) {
        perror("fread");
        fclose(fp);
        free(data);
        return NULL;
    }

    fclose(fp);

    Image *image = malloc(sizeof(Image));
    if (!image) {
        perror("malloc");
        free(data);
        return NULL;
    }
    image->width = width;
    image->height = height;
    image->data = data;

    return image;
}

void free_image(Image *image) {
    free(image->data);
    free(image);
}

Image *create_watermarked_image(Image *image, const char *watermark) {
    int watermark_length = strlen(watermark);
    if (watermark_length > image->width * image->height) {
        fprintf(stderr, "Watermark is too long\n");
        return NULL;
    }

    Image *watermarked_image = malloc(sizeof(Image));
    if (!watermarked_image) {
        perror("malloc");
        return NULL;
    }
    watermarked_image->width = image->width;
    watermarked_image->height = image->height;
    watermarked_image->data = malloc(image->width * image->height * 3);
    if (!watermarked_image->data) {
        perror("malloc");
        free(watermarked_image);
        return NULL;
    }

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            int index = y * image->width * 3 + x * 3;

            // Embed the watermark in the least significant bit of the red channel
            watermarked_image->data[index] = (image->data[index] & ~1) | (watermark[x + y * image->width] & 1);

            // Copy the green and blue channels
            watermarked_image->data[index + 1] = image->data[index + 1];
            watermarked_image->data[index + 2] = image->data[index + 2];
        }
    }

    return watermarked_image;
}

char *extract_watermark(Image *image) {
    char *watermark = malloc(image->width * image->height + 1);
    if (!watermark) {
        perror("malloc");
        return NULL;
    }

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            int index = y * image->width * 3 + x * 3;

            // Extract the watermark from the least significant bit of the red channel
            watermark[x + y * image->width] = (image->data[index] & 1) + '0';
        }
    }

    watermark[image->width * image->height] = '\0';

    return watermark;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <image file> <watermark>\n", argv[0]);
        return 1;
    }

    Image *image = load_image(argv[1]);
    if (!image) {
        return 1;
    }

    Image *watermarked_image = create_watermarked_image(image, argv[2]);
    if (!watermarked_image) {
        free_image(image);
        return 1;
    }

    char *watermark = extract_watermark(watermarked_image);
    if (!watermark) {
        free_image(image);
        free_image(watermarked_image);
        return 1;
    }

    printf("Watermark: %s\n", watermark);

    free(watermark);
    free_image(image);
    free_image(watermarked_image);

    return 0;
}