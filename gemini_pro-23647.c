//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Image structure
typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

// Load an image from a file
Image *load_image(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error loading image: %s\n", filename);
        return NULL;
    }

    // Read the header
    unsigned char header[14];
    if (fread(header, sizeof(unsigned char), 14, file) != 14) {
        fprintf(stderr, "Error reading image header\n");
        fclose(file);
        return NULL;
    }

    // Check the header
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: Not a BMP file\n");
        fclose(file);
        return NULL;
    }

    // Read the image data
    unsigned int size = *(unsigned int *)&header[2];
    unsigned int offset = *(unsigned int *)&header[10];
    unsigned char *data = malloc(size - offset);
    if (!data) {
        fprintf(stderr, "Error allocating memory for image data\n");
        fclose(file);
        return NULL;
    }

    if (fseek(file, offset, SEEK_SET) != 0) {
        fprintf(stderr, "Error seeking to image data\n");
        fclose(file);
        free(data);
        return NULL;
    }

    if (fread(data, sizeof(unsigned char), size - offset, file) != size - offset) {
        fprintf(stderr, "Error reading image data\n");
        fclose(file);
        free(data);
        return NULL;
    }

    fclose(file);

    // Create the image struct
    Image *image = malloc(sizeof(Image));
    if (!image) {
        fprintf(stderr, "Error allocating memory for image struct\n");
        free(data);
        return NULL;
    }

    image->width = *(unsigned int *)&header[18];
    image->height = *(unsigned int *)&header[22];
    image->data = data;

    return image;
}

// Save an image to a file
void save_image(const Image *image, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error saving image: %s\n", filename);
        return;
    }

    // Write the header
    unsigned char header[14] = {
        'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0
    };
    *(unsigned int *)&header[2] = sizeof(unsigned char) * image->width * image->height + sizeof(header);
    *(unsigned int *)&header[10] = sizeof(header);

    if (fwrite(header, sizeof(unsigned char), 14, file) != 14) {
        fprintf(stderr, "Error writing image header\n");
        fclose(file);
        return;
    }

    // Write the image data
    if (fwrite(image->data, sizeof(unsigned char), image->width * image->height, file) != image->width * image->height) {
        fprintf(stderr, "Error writing image data\n");
        fclose(file);
        return;
    }

    fclose(file);
}

// Invert the colors of an image
void invert_image(Image *image) {
    for (int i = 0; i < image->width * image->height; i++) {
        image->data[i] = 255 - image->data[i];
    }
}

// Convert an image to grayscale
void grayscale_image(Image *image) {
    for (int i = 0; i < image->width * image->height; i++) {
        unsigned char gray = (image->data[i] + image->data[i + 1] + image->data[i + 2]) / 3;
        image->data[i] = gray;
        image->data[i + 1] = gray;
        image->data[i + 2] = gray;
    }
}

// Rotate an image by 90 degrees clockwise
void rotate_image(Image *image) {
    int new_width = image->height;
    int new_height = image->width;
    unsigned char *new_data = malloc(new_width * new_height * sizeof(unsigned char));
    if (!new_data) {
        fprintf(stderr, "Error allocating memory for rotated image\n");
        return;
    }

    for (int i = 0; i < image->width; i++) {
        for (int j = 0; j < image->height; j++) {
            new_data[(j * new_width) + (image->width - i - 1)] = image->data[(i * image->width) + j];
        }
    }

    free(image->data);
    image->data = new_data;
    image->width = new_width;
    image->height = new_height;
}

// Flip an image horizontally
void flip_image(Image *image) {
    for (int i = 0; i < image->width * image->height; i += 3) {
        unsigned char temp = image->data[i];
        image->data[i] = image->data[i + 2];
        image->data[i + 2] = temp;
    }
}

// Apply a filter to an image
void filter_image(Image *image, float *filter, int filter_width, int filter_height) {
    int new_width = image->width - filter_width + 1;
    int new_height = image->height - filter_height + 1;
    unsigned char *new_data = malloc(new_width * new_height * sizeof(unsigned char));
    if (!new_data) {
        fprintf(stderr, "Error allocating memory for filtered image\n");
        return;
    }

    for (int i = 0; i < new_width; i++) {
        for (int j = 0; j < new_height; j++) {
            float sum = 0;
            for (int k = 0; k < filter_width; k++) {
                for (int l = 0; l < filter_height; l++) {
                    sum += image->data[(i + k) * image->width + (j + l)] * filter[k * filter_width + l];
                }
            }
            new_data[i * new_width + j] = (unsigned char)fmin(fmax(sum, 0), 255);
        }
    }

    free(image->data);
    image->data = new_data;
    image->width = new_width;
    image->height = new_height;
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
        return 1;
    }

    // Load the image
    Image *image = load_image(argv[1]);
    if (!image) {
        return 1;
    }

    // Invert the colors of the image
    invert_image(image);

    // Convert the image to grayscale
    grayscale_image(image);

    // Rotate the image by 90 degrees clockwise
    rotate_image(image);

    // Flip the image horizontally
    flip_image(image);

    // Apply a filter to the image
    float filter[] = {
        0.0, -1.0, 0.0,
        -1.0, 5.0, -1.0,
        0.0, -1.0, 0.0
    };
    filter_image(image, filter, 3, 3);

    // Save the image to a file
    save_image(image, "filtered.bmp");

    // Free the image memory
    free(image->data);
    free(image);

    return 0;
}