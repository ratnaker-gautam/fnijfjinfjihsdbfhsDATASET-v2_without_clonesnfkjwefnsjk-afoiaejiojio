//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    unsigned char *data;
    int width, height;
} Image;

Image *load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return NULL;
    }

    Image *image = malloc(sizeof(Image));
    if (!image) {
        fprintf(stderr, "Error allocating memory for image\n");
        fclose(fp);
        return NULL;
    }

    // Read header
    unsigned char header[18];
    if (fread(header, sizeof(header), 1, fp) != 1) {
        fprintf(stderr, "Error reading header\n");
        fclose(fp);
        free(image);
        return NULL;
    }

    // Check if it's a BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: not a BMP file\n");
        fclose(fp);
        free(image);
        return NULL;
    }

    // Read width and height
    image->width = *(int *)&header[18];
    image->height = *(int *)&header[22];

    // Allocate memory for data
    image->data = malloc(image->width * image->height * 3);
    if (!image->data) {
        fprintf(stderr, "Error allocating memory for image data\n");
        fclose(fp);
        free(image);
        return NULL;
    }

    // Read data
    if (fread(image->data, image->width * image->height * 3, 1, fp) != 1) {
        fprintf(stderr, "Error reading image data\n");
        fclose(fp);
        free(image->data);
        free(image);
        return NULL;
    }

    fclose(fp);
    return image;
}

void save_image(const Image *image, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return;
    }

    // Write header
    unsigned char header[18] = {
        'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0,
        54, 0, 0, 0, 40, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0
    };

    *(int *)&header[2] = image->width * image->height * 3 + 54;
    *(int *)&header[18] = image->width;
    *(int *)&header[22] = image->height;
    *(int *)&header[28] = 24;

    fwrite(header, sizeof(header), 1, fp);

    // Write data
    fwrite(image->data, image->width * image->height * 3, 1, fp);

    fclose(fp);
}

void flip_image(Image *image) {
    for (int y = 0; y < image->height / 2; y++) {
        for (int x = 0; x < image->width; x++) {
            unsigned char tmp = image->data[y * image->width * 3 + x * 3 + 0];
            image->data[y * image->width * 3 + x * 3 + 0] = image->data[(image->height - y - 1) * image->width * 3 + x * 3 + 0];
            image->data[(image->height - y - 1) * image->width * 3 + x * 3 + 0] = tmp;

            tmp = image->data[y * image->width * 3 + x * 3 + 1];
            image->data[y * image->width * 3 + x * 3 + 1] = image->data[(image->height - y - 1) * image->width * 3 + x * 3 + 1];
            image->data[(image->height - y - 1) * image->width * 3 + x * 3 + 1] = tmp;

            tmp = image->data[y * image->width * 3 + x * 3 + 2];
            image->data[y * image->width * 3 + x * 3 + 2] = image->data[(image->height - y - 1) * image->width * 3 + x * 3 + 2];
            image->data[(image->height - y - 1) * image->width * 3 + x * 3 + 2] = tmp;
        }
    }
}

void adjust_brightness_contrast(Image *image, double brightness, double contrast) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            double r = image->data[y * image->width * 3 + x * 3 + 0];
            double g = image->data[y * image->width * 3 + x * 3 + 1];
            double b = image->data[y * image->width * 3 + x * 3 + 2];

            // Apply brightness and contrast adjustments
            r = (r + brightness) * contrast;
            g = (g + brightness) * contrast;
            b = (b + brightness) * contrast;

            // Clamp values to 0-255
            r = fmin(fmax(r, 0), 255);
            g = fmin(fmax(g, 0), 255);
            b = fmin(fmax(b, 0), 255);

            // Write new values to image data
            image->data[y * image->width * 3 + x * 3 + 0] = (unsigned char)r;
            image->data[y * image->width * 3 + x * 3 + 1] = (unsigned char)g;
            image->data[y * image->width * 3 + x * 3 + 2] = (unsigned char)b;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input file> [output file]\n", argv[0]);
        return 1;
    }

    const char *input_filename = argv[1];
    const char *output_filename = argc > 2 ? argv[2] : "output.bmp";

    Image *image = load_image(input_filename);
    if (!image) {
        return 1;
    }

    // Flip image vertically
    flip_image(image);

    // Adjust brightness and contrast
    adjust_brightness_contrast(image, 50, 1.2);

    save_image(image, output_filename);

    free(image->data);
    free(image);

    return 0;
}