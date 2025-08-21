//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// Define the image structure
typedef struct {
    unsigned char *data;
    int width;
    int height;
} Image;

// Load an image from a file
Image *load_image(const char *filename) {
    // Open the file
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error opening file '%s'\n", filename);
        return NULL;
    }

    // Read the header
    unsigned char header[14];
    if (fread(header, 1, 14, file) != 14) {
        fprintf(stderr, "Error reading header from file '%s'\n", filename);
        fclose(file);
        return NULL;
    }

    // Check if the file is a BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: '%s' is not a BMP file\n", filename);
        fclose(file);
        return NULL;
    }

    // Get the image dimensions
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];
    if (width <= 0 || height <= 0) {
        fprintf(stderr, "Error: Invalid image dimensions in file '%s'\n", filename);
        fclose(file);
        return NULL;
    }

    // Allocate memory for the image data
    Image *image = malloc(sizeof(Image));
    if (!image) {
        fprintf(stderr, "Error allocating memory for image\n");
        fclose(file);
        return NULL;
    }

    image->data = malloc(width * height * 3);
    if (!image->data) {
        fprintf(stderr, "Error allocating memory for image data\n");
        free(image);
        fclose(file);
        return NULL;
    }

    // Read the image data
    if (fread(image->data, 1, width * height * 3, file) != width * height * 3) {
        fprintf(stderr, "Error reading image data from file '%s'\n", filename);
        free(image->data);
        free(image);
        fclose(file);
        return NULL;
    }

    // Close the file
    fclose(file);

    // Set the image dimensions
    image->width = width;
    image->height = height;

    // Return the image
    return image;
}

// Save an image to a file
int save_image(const char *filename, Image *image) {
    // Open the file
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error opening file '%s'\n", filename);
        return -1;
    }

    // Write the header
    unsigned char header[14] = {'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0};
    *(int *)&header[2] = image->width * image->height * 3 + 14;
    *(int *)&header[18] = image->width;
    *(int *)&header[22] = image->height;
    if (fwrite(header, 1, 14, file) != 14) {
        fprintf(stderr, "Error writing header to file '%s'\n", filename);
        fclose(file);
        return -1;
    }

    // Write the image data
    if (fwrite(image->data, 1, image->width * image->height * 3, file) != image->width * image->height * 3) {
        fprintf(stderr, "Error writing image data to file '%s'\n", filename);
        fclose(file);
        return -1;
    }

    // Close the file
    fclose(file);

    // Return 0 on success
    return 0;
}

// Flip an image vertically
void flip_vertical(Image *image) {
    for (int i = 0; i < image->width; i++) {
        for (int j = 0; j < image->height / 2; j++) {
            unsigned char tmp = image->data[i + j * image->width * 3];
            image->data[i + j * image->width * 3] = image->data[i + (image->height - j - 1) * image->width * 3];
            image->data[i + (image->height - j - 1) * image->width * 3] = tmp;
        }
    }
}

// Flip an image horizontally
void flip_horizontal(Image *image) {
    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width / 2; j++) {
            unsigned char tmp = image->data[i * image->width * 3 + j];
            image->data[i * image->width * 3 + j] = image->data[i * image->width * 3 + image->width - j - 1];
            image->data[i * image->width * 3 + image->width - j - 1] = tmp;
        }
    }
}

// Change the brightness of an image
void change_brightness(Image *image, int brightness) {
    for (int i = 0; i < image->width * image->height * 3; i++) {
        image->data[i] = (unsigned char)(image->data[i] + brightness);
    }
}

// Change the contrast of an image
void change_contrast(Image *image, float contrast) {

  int max_value = 255;
  int mid_value = 128;

  for (int i = 0; i < image->width * image->height * 3; i++) {
    image->data[i] = (unsigned char)((image->data[i] - mid_value) * contrast + mid_value);
  }
}

// Main function
int main(int argc, char **argv) {
    // Check if the user has provided enough arguments
    if (argc < 4) {
        fprintf(stderr, "Usage: %s <input_file> <output_file> <operation>\n", argv[0]);
        return 1;
    }

    // Load the input image
    Image *image = load_image(argv[1]);
    if (!image) {
        return 1;
    }

    // Perform the specified operation on the image
    if (strcmp(argv[3], "flip_vertical") == 0) {
        flip_vertical(image);
    } else if (strcmp(argv[3], "flip_horizontal") == 0) {
        flip_horizontal(image);
    } else if (strcmp(argv[3], "change_brightness") == 0) {
        if (argc < 5) {
            fprintf(stderr, "Usage: %s <input_file> <output_file> change_brightness <brightness>\n", argv[0]);
            return 1;
        }

        int brightness = atoi(argv[4]);
        change_brightness(image, brightness);
    } else if (strcmp(argv[3], "change_contrast") == 0) {
        if (argc < 5) {
            fprintf(stderr, "Usage: %s <input_file> <output_file> change_contrast <contrast>\n", argv[0]);
            return 1;
        }
        float contrast = atof(argv[4]);
        change_contrast(image, contrast);
    } else {
        fprintf(stderr, "Error: Invalid operation '%s'\n", argv[3]);
        return 1;
    }

    // Save the output image
    if (save_image(argv[2], image) != 0) {
        return 1;
    }

    // Free the image data
    free(image->data);
    free(image);

    // Return 0 on success
    return 0;
}