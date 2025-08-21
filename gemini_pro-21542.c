//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

// Define the image structure
typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

// Load an image from a file
Image *load_image(const char *filename) {
    // Open the file
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("fopen");
        return NULL;
    }

    // Read the header
    unsigned char header[14];
    if (fread(header, 1, 14, fp) != 14) {
        perror("fread");
        fclose(fp);
        return NULL;
    }

    // Check the header
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Invalid BMP file\n");
        fclose(fp);
        return NULL;
    }

    // Read the width and height
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Read the data
    unsigned char *data = malloc(width * height);
    if (data == NULL) {
        perror("malloc");
        fclose(fp);
        return NULL;
    }
    if (fread(data, 1, width * height, fp) != width * height) {
        perror("fread");
        fclose(fp);
        free(data);
        return NULL;
    }

    // Close the file
    fclose(fp);

    // Return the image
    Image *image = malloc(sizeof(Image));
    if (image == NULL) {
        perror("malloc");
        free(data);
        return NULL;
    }
    image->width = width;
    image->height = height;
    image->data = data;

    return image;
}

// Save an image to a file
int save_image(const char *filename, Image *image) {
    // Open the file
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }

    // Write the header
    unsigned char header[14] = {
        'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0
    };
    *(int *)&header[18] = image->width;
    *(int *)&header[22] = image->height;
    if (fwrite(header, 1, 14, fp) != 14) {
        perror("fwrite");
        fclose(fp);
        return -1;
    }

    // Write the data
    if (fwrite(image->data, 1, image->width * image->height, fp) != image->width * image->height) {
        perror("fwrite");
        fclose(fp);
        return -1;
    }

    // Close the file
    fclose(fp);

    return 0;
}

// Flip an image horizontally
void flip_horizontal(Image *image) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width / 2; x++) {
            unsigned char temp = image->data[y * image->width + x];
            image->data[y * image->width + x] = image->data[y * image->width + image->width - x - 1];
            image->data[y * image->width + image->width - x - 1] = temp;
        }
    }
}

// Flip an image vertically
void flip_vertical(Image *image) {
    for (int y = 0; y < image->height / 2; y++) {
        for (int x = 0; x < image->width; x++) {
            unsigned char temp = image->data[y * image->width + x];
            image->data[y * image->width + x] = image->data[(image->height - y - 1) * image->width + x];
            image->data[(image->height - y - 1) * image->width + x] = temp;
        }
    }
}

// Change the brightness of an image
void change_brightness(Image *image, int brightness) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            int value = image->data[y * image->width + x] + brightness;
            if (value < 0) {
                value = 0;
            } else if (value > 255) {
                value = 255;
            }
            image->data[y * image->width + x] = value;
        }
    }
}

// Change the contrast of an image
void change_contrast(Image *image, float contrast) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            int value = (image->data[y * image->width + x] - 128) * contrast + 128;
            if (value < 0) {
                value = 0;
            } else if (value > 255) {
                value = 255;
            }
            image->data[y * image->width + x] = value;
        }
    }
}

// Main function
int main(int argc, char **argv) {
    // Check the arguments
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input file> <output file> <operation>\n", argv[0]);
        return 1;
    }

    // Load the image
    Image *image = load_image(argv[1]);
    if (image == NULL) {
        fprintf(stderr, "Error loading image %s\n", argv[1]);
        return 1;
    }

    // Perform the operation
    if (strcmp(argv[3], "flip_horizontal") == 0) {
        flip_horizontal(image);
    } else if (strcmp(argv[3], "flip_vertical") == 0) {
        flip_vertical(image);
    } else if (strcmp(argv[3], "change_brightness") == 0) {
        int brightness = atoi(argv[4]);
        change_brightness(image, brightness);
    } else if (strcmp(argv[3], "change_contrast") == 0) {
        float contrast = atof(argv[4]);
        change_contrast(image, contrast);
    } else {
        fprintf(stderr, "Invalid operation %s\n", argv[3]);
        return 1;
    }

    // Save the image
    if (save_image(argv[2], image) != 0) {
        fprintf(stderr, "Error saving image %s\n", argv[2]);
        return 1;
    }

    // Free the image
    free(image->data);
    free(image);

    return 0;
}