//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BITS 8

typedef struct {
    unsigned char *data;
    int width;
    int height;
    int bpp;
} Image;

Image *load_image(const char *filename) {
    FILE *fp;
    Image *image;
    unsigned char header[54];

    if ((fp = fopen(filename, "rb")) == NULL) {
        printf("Error: could not open file %s\n", filename);
        return NULL;
    }

    if (fread(header, 1, 54, fp) != 54) {
        printf("Error: could not read header from file %s\n", filename);
        fclose(fp);
        return NULL;
    }

    if (header[0] != 'B' || header[1] != 'M') {
        printf("Error: file %s is not a valid BMP file\n", filename);
        fclose(fp);
        return NULL;
    }

    image = malloc(sizeof(Image));
    if (image == NULL) {
        printf("Error: could not allocate memory for image\n");
        fclose(fp);
        return NULL;
    }

    image->width = *(int *)&header[18];
    image->height = *(int *)&header[22];
    image->bpp = *(int *)&header[28];

    if (image->bpp != 24) {
        printf("Error: file %s is not a 24-bit BMP file\n", filename);
        fclose(fp);
        return NULL;
    }

    image->data = malloc(image->width * image->height * 3);
    if (image->data == NULL) {
        printf("Error: could not allocate memory for image data\n");
        fclose(fp);
        return NULL;
    }

    if (fread(image->data, 1, image->width * image->height * 3, fp) != image->width * image->height * 3) {
        printf("Error: could not read image data from file %s\n", filename);
        fclose(fp);
        return NULL;
    }

    fclose(fp);

    return image;
}

void save_image(const char *filename, Image *image) {
    FILE *fp;
    unsigned char header[54];

    if ((fp = fopen(filename, "wb")) == NULL) {
        printf("Error: could not open file %s\n", filename);
        return;
    }

    memset(header, 0, 54);
    header[0] = 'B';
    header[1] = 'M';
    *(int *)&header[18] = image->width;
    *(int *)&header[22] = image->height;
    *(int *)&header[28] = image->bpp;

    if (fwrite(header, 1, 54, fp) != 54) {
        printf("Error: could not write header to file %s\n", filename);
        fclose(fp);
        return;
    }

    if (fwrite(image->data, 1, image->width * image->height * 3, fp) != image->width * image->height * 3) {
        printf("Error: could not write image data to file %s\n", filename);
        fclose(fp);
        return;
    }

    fclose(fp);
}

void watermark_image(Image *image, const char *message) {
    int i, j, k, l, m, n;
    int bit_count = 0;
    int message_length = strlen(message);

    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            for (k = 0; k < image->bpp / 8; k++) {
                for (l = 0; l < 8; l++) {
                    if (bit_count < message_length * 8) {
                        m = (message[bit_count / 8] >> (7 - (bit_count % 8))) & 1;
                        n = (image->data[i * image->width * image->bpp / 8 + j * image->bpp / 8 + k] >> (7 - l)) & 1;
                        if (m != n) {
                            image->data[i * image->width * image->bpp / 8 + j * image->bpp / 8 + k] ^= (1 << (7 - l));
                        }
                        bit_count++;
                    }
                }
            }
        }
    }
}

char *extract_watermark(Image *image) {
    int i, j, k, l, m, n;
    int bit_count = 0;
    char *message = malloc(MAX_BITS + 1);

    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            for (k = 0; k < image->bpp / 8; k++) {
                for (l = 0; l < 8; l++) {
                    if (bit_count < MAX_BITS) {
                        m = (image->data[i * image->width * image->bpp / 8 + j * image->bpp / 8 + k] >> (7 - l)) & 1;
                        message[bit_count / 8] |= (m << (7 - (bit_count % 8)));
                        bit_count++;
                    }
                }
            }
        }
    }

    message[MAX_BITS] = '\0';

    return message;
}

int main() {
    Image *image;
    char *message;

    image = load_image("image.bmp");
    if (image == NULL) {
        return 1;
    }

    watermark_image(image, "Hello, world!");

    save_image("watermarked_image.bmp", image);

    message = extract_watermark(image);
    printf("Watermarked message: %s\n", message);

    free(message);
    free(image->data);
    free(image);

    return 0;
}