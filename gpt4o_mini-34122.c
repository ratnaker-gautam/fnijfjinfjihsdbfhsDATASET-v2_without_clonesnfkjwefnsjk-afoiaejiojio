//GPT-4o-mini DATASET v1.0 Category: Image to ASCII art converter ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100

// ASCII characters from light to dark
const char* ascii_chars = " .:-=+*%@#";

typedef struct {
    unsigned char r, g, b;
} Pixel;

typedef struct {
    Pixel pixels[MAX_WIDTH][MAX_HEIGHT];
    int width, height;
} Image;

Image* load_image(const char* filename);
void convert_to_ascii(Image* image, const char* output_filename);
void free_image(Image* image);
int get_luminance(Pixel pixel);
char get_ascii_character(int lum);

int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_image.ppm> <output_ascii.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Image* image = load_image(argv[1]);
    if (!image) {
        fprintf(stderr, "Error loading image: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    convert_to_ascii(image, argv[2]);
    free_image(image);

    return EXIT_SUCCESS;
}

Image* load_image(const char* filename) {
    FILE* fp = fopen(filename, "rb");
    if (!fp) {
        return NULL;
    }

    char header[3];
    fscanf(fp, "%s", header);
    if (header[0] != 'P' || header[1] != '6') {
        fclose(fp);
        return NULL;
    }

    Image* image = (Image*)malloc(sizeof(Image));
    fscanf(fp, "%d %d", &image->width, &image->height);
    int max_color;
    fscanf(fp, "%d", &max_color);
    fgetc(fp);  // Skip the newline

    if (image->width > MAX_WIDTH || image->height > MAX_HEIGHT) {
        fclose(fp);
        free(image);
        return NULL;
    }

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            fread(&image->pixels[x][y], sizeof(Pixel), 1, fp);
        }
    }

    fclose(fp);
    return image;
}

void convert_to_ascii(Image* image, const char* output_filename) {
    FILE* outfile = fopen(output_filename, "w");
    if (!outfile) {
        return;
    }

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            int lum = get_luminance(image->pixels[x][y]);
            char ascii_char = get_ascii_character(lum);
            fputc(ascii_char, outfile);
        }
        fputc('\n', outfile);
    }

    fclose(outfile);
}

int get_luminance(Pixel pixel) {
    // Using a weighted sum to calculate the brightness
    return (0.299 * pixel.r + 0.587 * pixel.g + 0.114 * pixel.b) / 255 * (sizeof(ascii_chars) - 2);
}

char get_ascii_character(int lum) {
    // Get ASCII character based on luminance
    return ascii_chars[lum];
}

void free_image(Image* image) {
    free(image);
}