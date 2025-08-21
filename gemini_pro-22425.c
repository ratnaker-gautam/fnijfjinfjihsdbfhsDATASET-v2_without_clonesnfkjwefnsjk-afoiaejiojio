//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *data;
    int width, height;
} Image;

Image *read_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return NULL;
    }

    Image *img = malloc(sizeof(Image));
    if (img == NULL) {
        fprintf(stderr, "Error: could not allocate memory for image\n");
        fclose(fp);
        return NULL;
    }

    // Read the header
    unsigned char header[18];
    if (fread(header, 1, 18, fp) != 18) {
        fprintf(stderr, "Error: could not read header from file %s\n", filename);
        fclose(fp);
        free(img);
        return NULL;
    }

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: file %s is not a valid BMP file\n", filename);
        fclose(fp);
        free(img);
        return NULL;
    }

    // Read the image dimensions
    img->width = header[18] | (header[19] << 8);
    img->height = header[22] | (header[23] << 8);

    // Read the image data
    img->data = malloc(img->width * img->height * 3);
    if (img->data == NULL) {
        fprintf(stderr, "Error: could not allocate memory for image data\n");
        fclose(fp);
        free(img);
        return NULL;
    }

    if (fread(img->data, 1, img->width * img->height * 3, fp) != img->width * img->height * 3) {
        fprintf(stderr, "Error: could not read image data from file %s\n", filename);
        fclose(fp);
        free(img->data);
        free(img);
        return NULL;
    }

    fclose(fp);

    return img;
}

void write_image(const Image *img, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return;
    }

    // Write the header
    unsigned char header[18] = {
        'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0, 40, 0, 0, 0
    };

    header[2] = (img->width & 0xFF);
    header[3] = (img->width >> 8);
    header[4] = (img->height & 0xFF);
    header[5] = (img->height >> 8);

    if (fwrite(header, 1, 18, fp) != 18) {
        fprintf(stderr, "Error: could not write header to file %s\n", filename);
        fclose(fp);
        return;
    }

    // Write the image data
    if (fwrite(img->data, 1, img->width * img->height * 3, fp) != img->width * img->height * 3) {
        fprintf(stderr, "Error: could not write image data to file %s\n", filename);
        fclose(fp);
        return;
    }

    fclose(fp);
}

void flip_image_horizontally(Image *img) {
    for (int i = 0; i < img->width / 2; i++) {
        for (int j = 0; j < img->height; j++) {
            unsigned char temp = img->data[i + j * img->width];
            img->data[i + j * img->width] = img->data[img->width - i - 1 + j * img->width];
            img->data[img->width - i - 1 + j * img->width] = temp;
        }
    }
}

void flip_image_vertically(Image *img) {
    for (int i = 0; i < img->width; i++) {
        for (int j = 0; j < img->height / 2; j++) {
            unsigned char temp = img->data[i + j * img->width];
            img->data[i + j * img->width] = img->data[i + (img->height - j - 1) * img->width];
            img->data[i + (img->height - j - 1) * img->width] = temp;
        }
    }
}

void change_brightness(Image *img, double brightness) {
    for (int i = 0; i < img->width * img->height * 3; i++) {
        img->data[i] = (unsigned char)(img->data[i] * brightness);
    }
}

void change_contrast(Image *img, double contrast) {
    for (int i = 0; i < img->width * img->height * 3; i++) {
        img->data[i] = (unsigned char)((img->data[i] - 128) * contrast + 128);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input image file> <output image file>\n", argv[0]);
        return 1;
    }

    // Read the input image
    Image *img = read_image(argv[1]);
    if (img == NULL) {
        return 1;
    }

    // Flip the image horizontally
    flip_image_horizontally(img);

    // Flip the image vertically
    flip_image_vertically(img);

    // Change the brightness of the image
    change_brightness(img, 1.2);

    // Change the contrast of the image
    change_contrast(img, 1.5);

    // Write the output image
    write_image(img, argv[2]);

    // Free the memory allocated for the image
    free(img->data);
    free(img);

    return 0;
}