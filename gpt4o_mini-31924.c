//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

typedef struct {
    uint8_t r, g, b;
} Color;

typedef struct {
    int width;
    int height;
    uint8_t pixels[MAX_WIDTH][MAX_HEIGHT];
} Image;

void readPGM(const char *filename, Image *img) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Can't open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char buffer[16];
    fgets(buffer, sizeof(buffer), file);
    if (strcmp(buffer, "P5\n") != 0) {
        fprintf(stderr, "Not a PGM file\n");
        exit(EXIT_FAILURE);
    }

    fscanf(file, "%d %d\n255\n", &img->width, &img->height);
    
    fread(img->pixels, sizeof(uint8_t), img->width * img->height, file);
    fclose(file);
}

void writePGM(const char *filename, Image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Can't open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    fprintf(file, "P5\n%d %d\n255\n", img->width, img->height);
    fwrite(img->pixels, sizeof(uint8_t), img->width * img->height, file);
    fclose(file);
}

void embedWatermark(Image *img, const char *watermark, int x_offset, int y_offset) {
    for (int i = 0; watermark[i] != '\0'; i++) {
        int pixel_x = x_offset + (i % 8);
        int pixel_y = y_offset + (i / 8);

        if (pixel_x < img->width && pixel_y < img->height) {
            uint8_t watermark_pixel = (watermark[i] == 'X') ? 255 : 0; // 'X' is white, otherwise black
            img->pixels[pixel_x][pixel_y] = (img->pixels[pixel_x][pixel_y] + watermark_pixel) / 2; // Simple blending
        }
    }
}

void printNeonMessage(const char *message) {
    printf("\033[1;32m"); // Bright green text
    printf("🔆 %s 🔆\n", message);
    printf("\033[0m"); // Reset to default color
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <input.pgm> <output.pgm> <watermark> <x_offset> <y_offset>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Image img;
    const char *input_file = argv[1];
    const char *output_file = argv[2];
    const char *watermark = argv[3];
    int x_offset = atoi(argv[4]);
    int y_offset = atoi(argv[5]);

    printNeonMessage("Initiating cyber watermark embedding...");

    readPGM(input_file, &img);
    embedWatermark(&img, watermark, x_offset, y_offset);
    writePGM(output_file, &img);

    printNeonMessage("Watermark embedded successfully in the neon matrix!");
    
    return EXIT_SUCCESS;
}