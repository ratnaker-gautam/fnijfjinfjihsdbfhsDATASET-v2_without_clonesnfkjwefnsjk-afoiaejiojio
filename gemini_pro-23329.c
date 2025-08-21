//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int width;
    int height;
    int stride;
    unsigned char *data;
} Image;

Image *create_image(int width, int height) {
    Image *image = malloc(sizeof(Image));
    if (!image) return NULL;

    image->width = width;
    image->height = height;
    image->stride = width * 3;
    image->data = malloc(width * height * 3);
    if (!image->data) {
        free(image);
        return NULL;
    }

    return image;
}

void free_image(Image *image) {
    free(image->data);
    free(image);
}

int save_image(Image *image, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) return -1;

    fprintf(fp, "P6\n%d %d\n255\n", image->width, image->height);
    fwrite(image->data, 1, image->stride * image->height, fp);
    fclose(fp);

    return 0;
}

int main() {
    Image *image = create_image(64, 64);
    if (!image) {
        fprintf(stderr, "Error: could not create image.\n");
        return EXIT_FAILURE;
    }

    // Set the pixel data.
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            int i = y * image->stride + x * 3;

            // Set the pixel color.
            image->data[i + 0] = 0;  // red
            image->data[i + 1] = 255; // green
            image->data[i + 2] = 0;  // blue
        }
    }

    // Save the image to a file.
    if (save_image(image, "gratitude.ppm") != 0) {
        fprintf(stderr, "Error: could not save image.\n");
        free_image(image);
        return EXIT_FAILURE;
    }

    free_image(image);

    return EXIT_SUCCESS;
}