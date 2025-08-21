//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Image struct
typedef struct {
    unsigned char *data;
    int width, height;
} Image;

// Read an image from a file
Image *read_image(char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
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

    // Check if the file is a BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: invalid BMP file\n");
        fclose(fp);
        return NULL;
    }

    // Read the image data
    unsigned int filesize = *(unsigned int *)(header + 2);
    unsigned int offset = *(unsigned int *)(header + 10);
    unsigned char *data = (unsigned char *)malloc(filesize - offset);
    if (!data) {
        perror("malloc");
        fclose(fp);
        return NULL;
    }
    if (fread(data, 1, filesize - offset, fp) != filesize - offset) {
        perror("fread");
        fclose(fp);
        free(data);
        return NULL;
    }

    fclose(fp);

    // Create an image struct
    Image *image = (Image *)malloc(sizeof(Image));
    if (!image) {
        perror("malloc");
        free(data);
        return NULL;
    }
    image->data = data;
    image->width = *(unsigned int *)(header + 18);
    image->height = *(unsigned int *)(header + 22);

    return image;
}

// Write an image to a file
void write_image(char *filename, Image *image) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("fopen");
        return;
    }

    // Write the header
    unsigned char header[14];
    header[0] = 'B';
    header[1] = 'M';
    *(unsigned int *)(header + 2) = image->width * image->height * 3 + 54;
    *(unsigned int *)(header + 10) = 54;
    if (fwrite(header, 1, 14, fp) != 14) {
        perror("fwrite");
        fclose(fp);
        return;
    }

    // Write the image data
    if (fwrite(image->data, 1, image->width * image->height * 3, fp) != image->width * image->height * 3) {
        perror("fwrite");
        fclose(fp);
        return;
    }

    fclose(fp);
}

// Convert an image to ASCII art
char *image_to_ascii(Image *image) {
    // Create an array of ASCII characters
    char *ascii = (char *)malloc(image->width * image->height + 1);
    if (!ascii) {
        perror("malloc");
        return NULL;
    }

    // Convert each pixel to an ASCII character
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            // Get the pixel value
            unsigned char r = image->data[3 * (y * image->width + x) + 2];
            unsigned char g = image->data[3 * (y * image->width + x) + 1];
            unsigned char b = image->data[3 * (y * image->width + x) + 0];

            // Convert the pixel value to an ASCII character
            char c;
            if (r > 255/2 && g > 255/2 && b > 255/2) {
                c = ' ';
            } else if (r > 255/4 && g > 255/4 && b > 255/4) {
                c = ',';
            } else if (r > 255/8 && g > 255/8 && b > 255/8) {
                c = ';';
            } else if (r > 0 && g > 0 && b > 0) {
                c = ':';
            } else {
                c = '=';
            }

            // Add the ASCII character to the array
            ascii[y * image->width + x] = c;
        }
    }

    // Add a newline character to the end of the array
    ascii[image->width * image->height] = '\0';

    return ascii;
}

// Print an ASCII image
void print_ascii_image(char *ascii, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            printf("%c", ascii[y * width + x]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Error: usage: %s <input.bmp> <output.txt>\n", argv[0]);
        return 1;
    }

    // Read the image from a file
    Image *image = read_image(argv[1]);
    if (!image) {
        return 1;
    }

    // Convert the image to ASCII art
    char *ascii = image_to_ascii(image);
    if (!ascii) {
        free(image);
        return 1;
    }

    // Print the ASCII art to a file
    FILE *fp = fopen(argv[2], "w");
    if (!fp) {
        perror("fopen");
        free(image);
        free(ascii);
        return 1;
    }
    fprintf(fp, "%s", ascii);
    fclose(fp);

    // Free the image and ASCII art
    free(image);
    free(ascii);

    return 0;
}