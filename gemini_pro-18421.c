//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    unsigned char r, g, b;
} pixel;

pixel image[WIDTH][HEIGHT];

double brightness(pixel p) {
    return (double)(p.r + p.g + p.b) / 3;
}

char *ascii_chars = "@%#*+=-:. ";

char ascii(pixel p) {
    return ascii_chars[(int)(brightness(p) / 255 * (strlen(ascii_chars) - 1))];
}

void draw_image(void) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", ascii(image[x][y]));
        }
        printf("\n");
    }
}

void read_image(char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        printf("Error opening image file\n");
        exit(1);
    }
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fread(&image[x][y], sizeof(pixel), 1, fp);
        }
    }
    fclose(fp);
}

void write_image(char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        printf("Error writing image file\n");
        exit(1);
    }
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fwrite(&image[x][y], sizeof(pixel), 1, fp);
        }
    }
    fclose(fp);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: %s <input image> <output image>\n", argv[0]);
        exit(1);
    }
    read_image(argv[1]);
    draw_image();
    write_image(argv[2]);
    return 0;
}