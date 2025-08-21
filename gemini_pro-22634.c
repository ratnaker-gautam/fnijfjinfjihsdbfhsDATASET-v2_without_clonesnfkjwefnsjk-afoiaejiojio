//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *pixels;
    int width;
    int height;
} Image;

Image *load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        return NULL;
    }

    Image *image = malloc(sizeof(Image));
    if (!image) {
        fclose(fp);
        return NULL;
    }

    // Read the header
    unsigned char header[18];
    if (fread(header, 1, 18, fp) != 18) {
        fclose(fp);
        free(image);
        return NULL;
    }

    // Check if the file is a BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fclose(fp);
        free(image);
        return NULL;
    }

    // Get the image dimensions
    image->width = header[18] | (header[19] << 8);
    image->height = header[22] | (header[23] << 8);

    // Allocate memory for the pixels
    image->pixels = malloc(image->width * image->height * 3);
    if (!image->pixels) {
        fclose(fp);
        free(image);
        return NULL;
    }

    // Read the pixels
    if (fread(image->pixels, 1, image->width * image->height * 3, fp) != image->width * image->height * 3) {
        fclose(fp);
        free(image->pixels);
        free(image);
        return NULL;
    }

    fclose(fp);
    return image;
}

void free_image(Image *image) {
    free(image->pixels);
    free(image);
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input image> <output image> <watermark>\n", argv[0]);
        return 1;
    }

    Image *image = load_image(argv[1]);
    if (!image) {
        fprintf(stderr, "Error loading input image: %s\n", argv[1]);
        return 1;
    }

    const char *watermark = argv[3];
    int watermark_length = strlen(watermark);

    // Embed the watermark in the image
    int i, j, k;
    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            for (k = 0; k < 3; k++) {
                // Embed the watermark bit in the least significant bit of the pixel
                image->pixels[i * image->width * 3 + j * 3 + k] &= ~1;
                image->pixels[i * image->width * 3 + j * 3 + k] |= watermark[i * image->width * 3 + j * 3 + k % watermark_length] & 1;
            }
        }
    }

    // Save the watermarked image
    FILE *fp = fopen(argv[2], "wb");
    if (!fp) {
        fprintf(stderr, "Error saving output image: %s\n", argv[2]);
        return 1;
    }

    // Write the header
    fwrite(image->pixels, 1, image->width * image->height * 3, fp);

    fclose(fp);

    free_image(image);
    return 0;
}