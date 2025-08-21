//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define WIDTH 64
#define HEIGHT 64

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} pixel;

pixel canvas[WIDTH][HEIGHT];

void clear_canvas() {
    memset(canvas, 0, sizeof(canvas));
}

void set_pixel(int x, int y, uint8_t r, uint8_t g, uint8_t b) {
    canvas[x][y].r = r;
    canvas[x][y].g = g;
    canvas[x][y].b = b;
}

void save_image(const char *filename) {
    FILE *file = fopen(filename, "wb");

    if (!file) {
        printf("Error: Could not open file %s for writing.\n", filename);
        return;
    }

    fwrite("PM\n", 2, 1, file);
    fwrite("5\n", 1, 1, file);
    fwrite("255\n", 3, 1, file);
    fwrite("255\n", 3, 1, file);
    fwrite("64\n", 1, 1, file);
    fwrite("64\n", 1, 1, file);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pixel p = canvas[x][y];
            fwrite("255,", 6, 1, file);
            fwrite(&p.b, 1, 1, file);
            fwrite(",", 1, 1, file);
            fwrite(&p.g, 1, 1, file);
            fwrite(",", 1, 1, file);
            fwrite(&p.r, 1, 1, file);
            fwrite("\n", 1, 1, file);
        }
    }

    fclose(file);
    printf("Image saved to %s.\n", filename);
}

int main() {
    clear_canvas();

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x < 10 && y < 10) {
                set_pixel(x, y, 255, 0, 0); // Set pixels in the top-left corner to red
            }
            if (x == WIDTH / 2 && y == HEIGHT / 2) {
                set_pixel(x, y, 0, 255, 0); // Set the center pixel to green
            }
        }
    }

    save_image("output.ppm");

    return 0;
}