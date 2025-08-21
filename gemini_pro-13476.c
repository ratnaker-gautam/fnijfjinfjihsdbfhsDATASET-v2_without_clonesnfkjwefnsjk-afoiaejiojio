//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned char* data;
    int width, height;
    int channels;
} Image;

Image* readImage(char* filename) {
    FILE* fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "Error: could not open file '%s'.\n", filename);
        return NULL;
    }

    Image* img = malloc(sizeof(Image));
    if (!img) {
        fprintf(stderr, "Error: could not allocate memory for image.\n");
        fclose(fp);
        return NULL;
    }

    // Read header
    unsigned char header[54];
    if (fread(header, 1, 54, fp) != 54) {
        fprintf(stderr, "Error: could not read header from file '%s'.\n", filename);
        free(img);
        fclose(fp);
        return NULL;
    }

    // Check if it is a BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: file '%s' is not a BMP file.\n", filename);
        free(img);
        fclose(fp);
        return NULL;
    }

    // Read image dimensions
    img->width = *(int*)&header[18];
    img->height = *(int*)&header[22];

    // Check if the image is 24-bit (3 channels)
    if (header[28] != 24) {
        fprintf(stderr, "Error: file '%s' is not a 24-bit BMP file.\n", filename);
        free(img);
        fclose(fp);
        return NULL;
    }

    // Allocate memory for image data
    img->data = malloc(img->width * img->height * img->channels);
    if (!img->data) {
        fprintf(stderr, "Error: could not allocate memory for image data.\n");
        free(img);
        fclose(fp);
        return NULL;
    }

    // Read image data
    if (fread(img->data, 1, img->width * img->height * img->channels, fp) != img->width * img->height * img->channels) {
        fprintf(stderr, "Error: could not read image data from file '%s'.\n", filename);
        free(img->data);
        free(img);
        fclose(fp);
        return NULL;
    }

    fclose(fp);
    return img;
}

void writeImage(Image* img, char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error: could not open file '%s'.\n", filename);
        return;
    }

    // Write header
    unsigned char header[54] = {
        'B', 'M',              // Magic number
        0, 0, 0, 0,            // File size (filled in later)
        0, 0, 0, 0,            // Reserved
        54, 0, 0, 0,            // Offset to image data
        40, 0, 0, 0,            // Size of header
        0, 0, 0, 0,            // Image width
        0, 0, 0, 0,            // Image height
        1, 0,                   // Number of color planes
        24, 0,                   // Number of bits per pixel
        0, 0, 0, 0,            // Compression
        0, 0, 0, 0,            // Image data size
        0, 0, 0, 0,            // Horizontal resolution
        0, 0, 0, 0,            // Vertical resolution
        0, 0, 0, 0,            // Number of colors
        0, 0, 0, 0             // Important colors
    };

    *(int*)&header[2] = 54 + img->width * img->height * img->channels;
    *(int*)&header[18] = img->width;
    *(int*)&header[22] = img->height;

    fwrite(header, 1, 54, fp);

    // Write image data
    fwrite(img->data, 1, img->width * img->height * img->channels, fp);

    fclose(fp);
}

void flipImage(Image* img) {
    for (int i = 0; i < img->height / 2; i++) {
        for (int j = 0; j < img->width; j++) {
            for (int k = 0; k < img->channels; k++) {
                unsigned char temp = img->data[(i * img->width + j) * img->channels + k];
                img->data[(i * img->width + j) * img->channels + k] = img->data[((img->height - i - 1) * img->width + j) * img->channels + k];
                img->data[((img->height - i - 1) * img->width + j) * img->channels + k] = temp;
            }
        }
    }
}

void changeBrightness(Image* img, int brightness) {
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            for (int k = 0; k < img->channels; k++) {
                img->data[(i * img->width + j) * img->channels + k] += brightness;
            }
        }
    }
}

void changeContrast(Image* img, float contrast) {
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            for (int k = 0; k < img->channels; k++) {
                img->data[(i * img->width + j) * img->channels + k] = 127 + contrast * (img->data[(i * img->width + j) * img->channels + k] - 127);
            }
        }
    }
}

int main() {
    char* filename = "image.bmp";
    Image* img = readImage(filename);
    if (!img) {
        return 1;
    }

    // Flip the image
    flipImage(img);

    // Change the brightness
    changeBrightness(img, 50);

    // Change the contrast
    changeContrast(img, 1.5);

    // Write the image to a new file
    writeImage(img, "new_image.bmp");

    free(img->data);
    free(img);
    return 0;
}