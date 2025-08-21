//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIMENSION 2048

typedef struct {
    int width;
    int height;
    unsigned char data[MAX_DIMENSION][MAX_DIMENSION];
} Image;

void load_pgm(const char *filename, Image *img) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Failed to open file %s\n", filename);
        exit(1);
    }

    char header[3];
    fscanf(file, "%s\n%d %d\n255\n", header, &img->width, &img->height);
    if (strcmp(header, "P5") != 0) {
        fprintf(stderr, "Unsupported PGM format\n");
        fclose(file);
        exit(1);
    }

    fread(img->data, sizeof(unsigned char), img->width * img->height, file);
    fclose(file);
}

void save_pgm(const char *filename, Image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Failed to open file %s\n", filename);
        exit(1);
    }

    fprintf(file, "P5\n%d %d\n255\n", img->width, img->height);
    fwrite(img->data, sizeof(unsigned char), img->width * img->height, file);
    fclose(file);
}

void apply_watermark(Image *img, const unsigned char watermark) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            if ((x % 10 == 0) && (y % 10 == 0)) {
                img->data[y][x] = (img->data[y][x] + watermark > 255) ? 255 : img->data[y][x] + watermark;
            }
        }
    }
}

void print_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <input.pgm> <output.pgm> <watermark_value>\n", program_name);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        print_usage(argv[0]);
        return 1;
    }

    unsigned char watermark_value = (unsigned char) atoi(argv[3]);
    
    if (watermark_value > 255) {
        fprintf(stderr, "Watermark value must be between 0 and 255.\n");
        return 1;
    }
    
    Image img;
    load_pgm(argv[1], &img);

    printf("Original image dimensions: Width = %d, Height = %d\n", img.width, img.height);
    printf("Applying watermark with value: %d\n", watermark_value);

    apply_watermark(&img, watermark_value);

    save_pgm(argv[2], &img);
    printf("Watermarked image saved as: %s\n", argv[2]);

    return 0;
}