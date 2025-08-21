//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <time.h>

#define WIDTH 32
#define HEIGHT 32
#define MAX_COLOR 256
#define BUFFER_SIZE 1024

typedef struct {
    unsigned char r, g, b;
} Color;

Color palette[MAX_COLOR];
unsigned char image[WIDTH][HEIGHT];

void init_palette() {
    int i;
    for (i = 0; i < MAX_COLOR; i++) {
        palette[i].r = i / 5;
        palette[i].g = i / 3;
        palette[i].b = i % 3;
    }
}

void read_file(const char *filename) {
    FILE *fp;
    char line[BUFFER_SIZE];
    char token[BUFFER_SIZE];
    int x, y, color_index;

    fp = fopen(filename, "r");
    if (!fp) {
        fprintf(stderr, "Error opening file %s\n", filename);
        exit(1);
    }

    while (fgets(line, BUFFER_SIZE, fp)) {
        sscanf(line, "%s %d %d %s", token, &x, &y, token);
        color_index = atoi(token + 1);
        image[x][y] = color_index;
    }

    fclose(fp);
}

void generate_pixel(int x, int y) {
    int red, green, blue, hue;
    float saturation, brightness;

    hue = (image[x][y] % MAX_COLOR);
    red = palette[hue].r;
    green = palette[hue].g;
    blue = palette[hue].b;

    saturation = sqrt(pow(red - 128, 2) + pow(green - 128, 2) + pow(blue - 128, 2)) / 255;
    brightness = (red + green + blue) / 3;

    image[x][y] = (int) (saturation * 255);
    image[x][y] += (int) (brightness * 255);
}

void process_image() {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            generate_pixel(i, j);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input.txt>\n", argv[0]);
        exit(1);
    }

    init_palette();
    read_file(argv[1]);
    process_image();

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            putchar(palette[image[i][j]].r < 16 ? '0' : ' ');
            putchar(palette[image[i][j]].g < 16 ? '0' : ' ');
            putchar(palette[image[i][j]].b < 16 ? '0' : ' ');
            putchar('\n');
        }
    }

    return 0;
}