//GPT-4o-mini DATASET v1.0 Category: Image to ASCII art converter ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100
#define ASCII_CHARS "@%#*+=-:. "

typedef struct {
    unsigned char r, g, b;
} Pixel;

typedef struct {
    int width;
    int height;
    Pixel pixels[MAX_HEIGHT][MAX_WIDTH];
} Image;

void load_image(const char *filename, Image *img) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    // Read header (assuming PPM P6 format)
    char header[3];
    fscanf(file, "%2s", header);
    fscanf(file, "%d %d", &(img->width), &(img->height));
    int maxval;
    fscanf(file, "%d", &maxval);
    fgetc(file); // consume the newline character after maxval

    // Read pixel data
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            img->pixels[y][x].r = fgetc(file);
            img->pixels[y][x].g = fgetc(file);
            img->pixels[y][x].b = fgetc(file);
        }
    }

    fclose(file);
}

void convert_to_grayscale(Image *img, Image *gray) {
    gray->width = img->width;
    gray->height = img->height;

    for (int y = 0; y < gray->height; y++) {
        for (int x = 0; x < gray->width; x++) {
            Pixel *p = &img->pixels[y][x];
            unsigned char gray_val = (unsigned char)(0.299 * p->r + 0.587 * p->g + 0.114 * p->b);
            gray->pixels[y][x] = (Pixel){gray_val, gray_val, gray_val}; // Set R, G, B to the same gray value
        }
    }
}

char pixel_to_ascii(unsigned char gray) {
    int index = (gray * (strlen(ASCII_CHARS) - 1)) / 255; // Scale gray to ASCII index
    return ASCII_CHARS[index];
}

void generate_ascii_art(const Image *gray, FILE *output) {
    for (int y = 0; y < gray->height; y++) {
        for (int x = 0; x < gray->width; x++) {
            char ascii_char = pixel_to_ascii(gray->pixels[y][x].r);
            fputc(ascii_char, output);
        }
        fputc('\n', output);
    }
}

void cleanup_image(Image *img) {
    // For this example, there's nothing to clean up
    // Normally you'd free dynamically allocated memory
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input.ppm> <output.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Image img = {0};
    Image gray = {0};

    load_image(argv[1], &img);
    convert_to_grayscale(&img, &gray);

    FILE *output_file = fopen(argv[2], "w");
    if (!output_file) {
        perror("Failed to open output file");
        cleanup_image(&img);
        cleanup_image(&gray);
        return EXIT_FAILURE;
    }

    fprintf(output_file, "Generated ASCII Art:\n");
    generate_ascii_art(&gray, output_file);
    
    fclose(output_file);

    cleanup_image(&img);
    cleanup_image(&gray);

    printf("ASCII art generated and saved to %s\n", argv[2]);
    return EXIT_SUCCESS;
}