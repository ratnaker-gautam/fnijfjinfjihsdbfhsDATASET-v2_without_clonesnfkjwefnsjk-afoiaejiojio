//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *data;
    int width, height, channels;
} Image;

Image *load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) return NULL;

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    unsigned char *data = malloc(size);
    if (!data) { fclose(fp); return NULL; }

    fread(data, 1, size, fp);
    fclose(fp);

    Image *image = malloc(sizeof(Image));
    if (!image) { free(data); return NULL; }

    image->data = data;
    image->width = 0;
    image->height = 0;
    image->channels = 0;

    return image;
}

void free_image(Image *image) {
    if (!image) return;
    if (image->data) free(image->data);
    free(image);
}

int main() {
    Image *image = load_image("image.bmp");
    if (!image) { printf("Error loading image\n"); return 1; }

    // Flip the image vertically
    for (int y = 0; y < image->height / 2; y++) {
        for (int x = 0; x < image->width; x++) {
            for (int c = 0; c < image->channels; c++) {
                unsigned char temp = image->data[(y * image->width + x) * image->channels + c];
                image->data[(y * image->width + x) * image->channels + c] = image->data[((image->height - y - 1) * image->width + x) * image->channels + c];
                image->data[((image->height - y - 1) * image->width + x) * image->channels + c] = temp;
            }
        }
    }

    // Change the brightness and contrast of the image
    float brightness = 0.5;
    float contrast = 1.2;
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            for (int c = 0; c < image->channels; c++) {
                unsigned char value = image->data[(y * image->width + x) * image->channels + c];
                value = (value - 128) * contrast + 128 + brightness;
                if (value < 0) value = 0;
                if (value > 255) value = 255;
                image->data[(y * image->width + x) * image->channels + c] = value;
            }
        }
    }

    // Save the image to a new file
    FILE *fp = fopen("output.bmp", "wb");
    if (!fp) { printf("Error saving image\n"); free_image(image); return 1; }

    fwrite(image->data, 1, image->width * image->height * image->channels, fp);
    fclose(fp);

    free_image(image);
    return 0;
}