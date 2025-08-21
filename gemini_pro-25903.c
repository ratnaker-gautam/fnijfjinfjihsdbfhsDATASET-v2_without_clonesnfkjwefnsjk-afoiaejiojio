//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    unsigned char r, g, b;
} pixel;

typedef struct {
    pixel pixels[WIDTH][HEIGHT];
} image;

void read_image(image *img, const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("Error opening file");
        exit(1);
    }

    fread(img, sizeof(image), 1, fp);
    fclose(fp);
}

void write_ascii_art(const image *img, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("Error opening file");
        exit(1);
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pixel p = img->pixels[x][y];
            int brightness = (p.r + p.g + p.b) / 3;
            char c;
            if (brightness < 64) {
                c = '#';
            } else if (brightness < 128) {
                c = '&';
            } else if (brightness < 192) {
                c = 'o';
            } else {
                c = ' ';
            }
            fprintf(fp, "%c", c);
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