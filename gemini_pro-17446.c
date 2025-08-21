//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

// Structure to represent an image
typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

// Load an image from a file
Image* load_image(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file '%s'\n", filename);
        return NULL;
    }

    // Read the header
    unsigned char header[10];
    if (fread(header, 10, 1, file) != 1) {
        fprintf(stderr, "Error: could not read header from file '%s'\n", filename);
        fclose(file);
        return NULL;
    }

    // Check if the file is a valid PPM file
    if (header[0] != 'P' || header[1] != '6') {
        fprintf(stderr, "Error: file '%s' is not a valid PPM file\n", filename);
        fclose(file);
        return NULL;
    }

    // Read the width and height
    int width, height;
    if (fscanf(file, "%d %d\n", &width, &height) != 2) {
        fprintf(stderr, "Error: could not read width and height from file '%s'\n", filename);
        fclose(file);
        return NULL;
    }

    // Read the maximum value
    int max_value;
    if (fscanf(file, "%d\n", &max_value) != 1) {
        fprintf(stderr, "Error: could not read maximum value from file '%s'\n", filename);
        fclose(file);
        return NULL;
    }

    // Allocate memory for the image data
    Image *image = malloc(sizeof(Image));
    if (image == NULL) {
        fprintf(stderr, "Error: could not allocate memory for image\n");
        fclose(file);
        return NULL;
    }

    image->width = width;
    image->height = height;
    image->data = malloc(width * height * 3);
    if (image->data == NULL) {
        fprintf(stderr, "Error: could not allocate memory for image data\n");
        free(image);
        fclose(file);
        return NULL;
    }

    // Read the image data
    if (fread(image->data, 1, width * height * 3, file) != width * height * 3) {
        fprintf(stderr, "Error: could not read image data from file '%s'\n", filename);
        free(image->data);
        free(image);
        fclose(file);
        return NULL;
    }

    fclose(file);

    return image;
}

// Save an image to a file
void save_image(const Image *image, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file '%s'\n", filename);
        return;
    }

    // Write the header
    fprintf(file, "P6\n%d %d\n255\n", image->width, image->height);

    // Write the image data
    fwrite(image->data, 1, image->width * image->height * 3, file);

    fclose(file);
}

// Flip an image horizontally
void flip_image_horizontally(Image *image) {
    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width / 2; j++) {
            unsigned char temp = image->data[i * image->width + j];
            image->data[i * image->width + j] = image->data[i * image->width + image->width - j - 1];
            image->data[i * image->width + image->width - j - 1] = temp;
        }
    }
}

// Flip an image vertically
void flip_image_vertically(Image *image) {
    for (int i = 0; i < image->height / 2; i++) {
        for (int j = 0; j < image->width; j++) {
            unsigned char temp = image->data[i * image->width + j];
            image->data[i * image->width + j] = image->data[(image->height - i - 1) * image->width + j];
            image->data[(image->height - i - 1) * image->width + j] = temp;
        }
    }
}

// Change the brightness of an image
void change_brightness(Image *image, int brightness) {
    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width; j++) {
            for (int k = 0; k < 3; k++) {
                int value = image->data[i * image->width + j * 3 + k] + brightness;
                if (value < 0) {
                    value = 0;
                } else if (value > 255) {
                    value = 255;
                }
                image->data[i * image->width + j * 3 + k] = value;
            }
        }
    }
}

// Change the contrast of an image
void change_contrast(Image *image, float contrast) {
    float factor = (259 * (contrast + 255)) / (255 * (259 - contrast));

    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width; j++) {
            for (int k = 0; k < 3; k++) {
                int value = factor * (image->data[i * image->width + j * 3 + k] - 128) + 128;
                if (value < 0) {
                    value = 0;
                } else if (value > 255) {
                    value = 255;
                }
                image->data[i * image->width + j * 3 + k] = value;
            }
        }
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s <input_image> <output_image> <operation>\n", argv[0]);
        fprintf(stderr, "Operations:\n");
        fprintf(stderr, "  - flip_horizontal\n");
        fprintf(stderr, "  - flip_vertical\n");
        fprintf(stderr, "  - change_brightness <brightness>\n");
        fprintf(stderr, "  - change_contrast <contrast>\n");
        return 1;
    }

    // Load the input image
    Image *image = load_image(argv[1]);
    if (image == NULL) {
        return 1;
    }

    // Perform the specified operation
    if (strcmp(argv[3], "flip_horizontal") == 0) {
        flip_image_horizontally(image);
    } else if (strcmp(argv[3], "flip_vertical") == 0) {
        flip_image_vertically(image);
    } else if (strcmp(argv[3], "change_brightness") == 0) {
        change_brightness(image, atoi(argv[4]));
    } else if (strcmp(argv[3], "change_contrast") == 0) {
        change_contrast(image, atof(argv[4]));
    } else {
        fprintf(stderr, "Error: invalid operation '%s'\n", argv[3]);
        free(image->data);
        free(image);
        return 1;
    }

    // Save the output image
    save_image(image, argv[2]);

    // Free the image data
    free(image->data);
    free(image);

    return 0;
}