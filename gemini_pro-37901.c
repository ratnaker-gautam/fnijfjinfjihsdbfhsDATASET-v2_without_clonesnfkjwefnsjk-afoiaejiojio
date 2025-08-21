//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100

typedef struct {
    unsigned char r, g, b;
} pixel;

typedef struct {
    int width, height;
    pixel data[MAX_WIDTH][MAX_HEIGHT];
} image;

char *ascii_chars = " .:-=+*#%@";

void read_image(image *img, const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("fopen");
        exit(1);
    }

    fscanf(fp, "%d %d\n", &img->width, &img->height);
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            fscanf(fp, "%hhu %hhu %hhu ", &img->data[i][j].r, &img->data[i][j].g, &img->data[i][j].b);
        }
    }

    fclose(fp);
}

void write_ascii_art(image *img, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("fopen");
        exit(1);
    }

    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            int index = img->data[i][j].r / 32;
            fprintf(fp, "%c", ascii_chars[index]);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input image> <output ASCII art>\n", argv[0]);
        exit(1);
    }

    image img;
    read_image(&img, argv[1]);
    write_ascii_art(&img, argv[2]);

    return 0;
}