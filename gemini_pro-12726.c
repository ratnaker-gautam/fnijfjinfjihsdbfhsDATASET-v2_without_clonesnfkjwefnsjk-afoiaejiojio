//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// Image data structure
typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

// Function to load an image from a file
Image *load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return NULL;
    }

    // Read the header
    unsigned char header[54];
    if (fread(header, 1, 54, fp) != 54) {
        fprintf(stderr, "Error reading header from file %s\n", filename);
        fclose(fp);
        return NULL;
    }

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: file %s is not a valid BMP file\n", filename);
        fclose(fp);
        return NULL;
    }

    // Get the image dimensions
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Allocate memory for the image data
    unsigned char *data = (unsigned char *)malloc(width * height * 3);
    if (data == NULL) {
        fprintf(stderr, "Error allocating memory for image data\n");
        fclose(fp);
        return NULL;
    }

    // Read the image data
    if (fread(data, 1, width * height * 3, fp) != width * height * 3) {
        fprintf(stderr, "Error reading image data from file %s\n", filename);
        fclose(fp);
        free(data);
        return NULL;
    }

    fclose(fp);

    // Create the Image object
    Image *image = (Image *)malloc(sizeof(Image));
    if (image == NULL) {
        fprintf(stderr, "Error allocating memory for Image object\n");
        free(data);
        return NULL;
    }

    image->width = width;
    image->height = height;
    image->data = data;

    return image;
}

// Function to save an image to a file
int save_image(const char *filename, const Image *image) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return -1;
    }

    // Write the header
    unsigned char header[54] = {
        'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0, 40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 24, 0};

    *(int *)&header[18] = image->width;
    *(int *)&header[22] = image->height;

    fwrite(header, 1, 54, fp);

    // Write the image data
    fwrite(image->data, 1, image->width * image->height * 3, fp);

    fclose(fp);

    return 0;
}

// Function to apply a filter to an image
void apply_filter(Image *image, int filter) {
    int i, j;

    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            int r = image->data[i * image->width * 3 + j * 3 + 0];
            int g = image->data[i * image->width * 3 + j * 3 + 1];
            int b = image->data[i * image->width * 3 + j * 3 + 2];

            switch (filter) {
                case 0: // Grayscale
                    image->data[i * image->width * 3 + j * 3 + 0] = (r + g + b) / 3;
                    image->data[i * image->width * 3 + j * 3 + 1] = (r + g + b) / 3;
                    image->data[i * image->width * 3 + j * 3 + 2] = (r + g + b) / 3;
                    break;
                case 1: // Sepia
                    image->data[i * image->width * 3 + j * 3 + 0] = (r * 0.393 + g * 0.769 + b * 0.189);
                    image->data[i * image->width * 3 + j * 3 + 1] = (r * 0.349 + g * 0.686 + b * 0.168);
                    image->data[i * image->width * 3 + j * 3 + 2] = (r * 0.272 + g * 0.534 + b * 0.131);
                    break;
                case 2: // Invert
                    image->data[i * image->width * 3 + j * 3 + 0] = 255 - r;
                    image->data[i * image->width * 3 + j * 3 + 1] = 255 - g;
                    image->data[i * image->width * 3 + j * 3 + 2] = 255 - b;
                    break;
            }
        }
    }
}

// Function to print the help message
void print_help() {
    printf("Usage: image_editor <input_file> <output_file> <filter>\n");
    printf("Available filters:\n");
    printf("  0: Grayscale\n");
    printf("  1: Sepia\n");
    printf("  2: Invert\n");
}

int main(int argc, char **argv) {
    if (argc != 4) {
        print_help();
        return -1;
    }

    // Load the input image
    Image *image = load_image(argv[1]);
    if (image == NULL) {
        return -1;
    }

    // Apply the filter to the image
    apply_filter(image, atoi(argv[3]));

    // Save the output image
    save_image(argv[2], image);

    // Free the image data
    free(image->data);
    free(image);

    return 0;
}