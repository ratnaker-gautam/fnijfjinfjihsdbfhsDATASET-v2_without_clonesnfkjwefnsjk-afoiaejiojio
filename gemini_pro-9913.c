//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 640
#define HEIGHT 480

typedef struct {
    unsigned char r, g, b;
} pixel;

pixel image[WIDTH * HEIGHT];

void read_image(char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("Error opening file");
        exit(1);
    }

    fread(image, sizeof(pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void write_ascii(char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("Error opening file");
        exit(1);
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int gray = (image[y * WIDTH + x].r + image[y * WIDTH + x].g + image[y * WIDTH + x].b) / 3;
            char c = ".,-~:;=!*#"[(int)round((double)gray / 255.0 * 10.0)];
            fprintf(fp, "%c", c);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input image> <output ASCII>\n", argv[0]);
        exit(1);
    }

    read_image(argv[1]);
    write_ascii(argv[2]);

    return 0;
}