//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Image dimensions
#define WIDTH 512
#define HEIGHT 512

// Image data type
typedef unsigned char pixel;

// Image structure
typedef struct {
    pixel data[WIDTH][HEIGHT];
} image;

// Load an image from a file
image* load_image(char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return NULL;
    }

    image* img = malloc(sizeof(image));
    if (img == NULL) {
        fprintf(stderr, "Error: could not allocate memory for image\n");
        fclose(file);
        return NULL;
    }

    fread(img->data, sizeof(pixel), WIDTH * HEIGHT, file);
    fclose(file);

    return img;
}

// Save an image to a file
void save_image(image* img, char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return;
    }

    fwrite(img->data, sizeof(pixel), WIDTH * HEIGHT, file);
    fclose(file);
}

// Flip an image horizontally
void flip_horizontal(image* img) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH / 2; j++) {
            pixel temp = img->data[i][j];
            img->data[i][j] = img->data[i][WIDTH - 1 - j];
            img->data[i][WIDTH - 1 - j] = temp;
        }
    }
}

// Flip an image vertically
void flip_vertical(image* img) {
    for (int i = 0; i < HEIGHT / 2; i++) {
        for (int j = 0; j < WIDTH; j++) {
            pixel temp = img->data[i][j];
            img->data[i][j] = img->data[HEIGHT - 1 - i][j];
            img->data[HEIGHT - 1 - i][j] = temp;
        }
    }
}

// Change the brightness of an image
void change_brightness(image* img, int brightness) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int new_brightness = img->data[i][j] + brightness;
            if (new_brightness < 0) {
                new_brightness = 0;
            } else if (new_brightness > 255) {
                new_brightness = 255;
            }
            img->data[i][j] = new_brightness;
        }
    }
}

// Change the contrast of an image
void change_contrast(image* img, float contrast) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            float new_contrast = (img->data[i][j] - 127.5) * contrast + 127.5;
            if (new_contrast < 0) {
                new_contrast = 0;
            } else if (new_contrast > 255) {
                new_contrast = 255;
            }
            img->data[i][j] = new_contrast;
        }
    }
}

// Main function
int main(int argc, char** argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input image> <output image>\n", argv[0]);
        return 1;
    }

    // Load the input image
    image* img = load_image(argv[1]);
    if (img == NULL) {
        return 1;
    }

    // Flip the image horizontally
    flip_horizontal(img);

    // Change the brightness of the image
    change_brightness(img, 50);

    // Change the contrast of the image
    change_contrast(img, 1.5);

    // Save the output image
    save_image(img, argv[2]);

    // Free the memory allocated for the image
    free(img);

    return 0;
}