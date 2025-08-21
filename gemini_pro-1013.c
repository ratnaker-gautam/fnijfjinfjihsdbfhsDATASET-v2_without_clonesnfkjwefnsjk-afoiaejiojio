//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

// A pixel in the image
typedef struct {
    unsigned char r, g, b;
} pixel;

// The image itself
typedef struct {
    int width, height;
    pixel *data;
} image;

// Load an image from a file
image *load_image(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("fopen");
        return NULL;
    }

    // Read the header
    unsigned char header[18];
    if (fread(header, 1, 18, file) != 18) {
        perror("fread");
        fclose(file);
        return NULL;
    }

    // Check if the file is a BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: Not a BMP file\n");
        fclose(file);
        return NULL;
    }

    // Get the image dimensions
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Allocate memory for the image data
    image *img = malloc(sizeof(image));
    img->width = width;
    img->height = height;
    img->data = malloc(width * height * sizeof(pixel));

    // Read the image data
    if (fread(img->data, 1, width * height * sizeof(pixel), file) != width * height * sizeof(pixel)) {
        perror("fread");
        free(img->data);
        free(img);
        fclose(file);
        return NULL;
    }

    fclose(file);
    return img;
}

// Save an image to a file
void save_image(const char *filename, image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("fopen");
        return;
    }

    // Write the header
    unsigned char header[18] = {
        'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0,
        54, 0, 0, 0, 40, 0, 0, 0, 0
    };
    *(int *)&header[2] = img->width * img->height * sizeof(pixel) + 54;
    *(int *)&header[18] = img->width;
    *(int *)&header[22] = img->height;
    if (fwrite(header, 1, 18, file) != 18) {
        perror("fwrite");
        fclose(file);
        return;
    }

    // Write the image data
    if (fwrite(img->data, 1, img->width * img->height * sizeof(pixel), file) != img->width * img->height * sizeof(pixel)) {
        perror("fwrite");
        fclose(file);
        return;
    }

    fclose(file);
}

// Flip an image vertically
void flip_vertical(image *img) {
    for (int i = 0; i < img->height / 2; i++) {
        for (int j = 0; j < img->width; j++) {
            pixel temp = img->data[i * img->width + j];
            img->data[i * img->width + j] = img->data[(img->height - i - 1) * img->width + j];
            img->data[(img->height - i - 1) * img->width + j] = temp;
        }
    }
}

// Flip an image horizontally
void flip_horizontal(image *img) {
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width / 2; j++) {
            pixel temp = img->data[i * img->width + j];
            img->data[i * img->width + j] = img->data[i * img->width + (img->width - j - 1)];
            img->data[i * img->width + (img->width - j - 1)] = temp;
        }
    }
}

// Adjust the brightness and contrast of an image
void adjust_brightness_contrast(image *img, float brightness, float contrast) {
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            pixel *p = &img->data[i * img->width + j];
            p->r = (unsigned char)fmax(0, fmin(255, p->r * contrast + brightness));
            p->g = (unsigned char)fmax(0, fmin(255, p->g * contrast + brightness));
            p->b = (unsigned char)fmax(0, fmin(255, p->b * contrast + brightness));
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
        return 1;
    }

    // Load the image
    image *img = load_image(argv[1]);
    if (!img) {
        return 1;
    }

    // Flip the image vertically
    flip_vertical(img);

    // Flip the image horizontally
    flip_horizontal(img);

    // Adjust the brightness and contrast
    adjust_brightness_contrast(img, 1.2, 1.5);

    // Save the image
    save_image("output.bmp", img);

    // Free the image data
    free(img->data);
    free(img);

    return 0;
}