//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100

typedef struct {
    unsigned char r, g, b;
} Color;

typedef struct {
    Color pixels[WIDTH][HEIGHT];
} Image;

Image *create_image(void) {
    Image *image = malloc(sizeof(Image));
    if (image == NULL) {
        return NULL;
    }
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image->pixels[i][j] = (Color) {0, 0, 0};
        }
    }
    return image;
}

void free_image(Image *image) {
    free(image);
}

void set_pixel(Image *image, int x, int y, Color color) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }
    image->pixels[x][y] = color;
}

Color get_pixel(Image *image, int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return (Color) {0, 0, 0};
    }
    return image->pixels[x][y];
}

void save_image(Image *image, char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        return;
    }
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            Color color = get_pixel(image, i, j);
            fwrite(&color.r, 1, 1, fp);
            fwrite(&color.g, 1, 1, fp);
            fwrite(&color.b, 1, 1, fp);
        }
    }
    fclose(fp);
}

int main(void) {
    Image *image = create_image();
    if (image == NULL) {
        return 1;
    }

    // Draw a circle
    int cx = WIDTH / 2;
    int cy = HEIGHT / 2;
    int radius = 50;
    for (int x = cx - radius; x <= cx + radius; x++) {
        for (int y = cy - radius; y <= cy + radius; y++) {
            int dx = x - cx;
            int dy = y - cy;
            if (dx * dx + dy * dy <= radius * radius) {
                set_pixel(image, x, y, (Color) {255, 0, 0});
            }
        }
    }

    // Draw a line
    int x1 = 0;
    int y1 = 0;
    int x2 = WIDTH - 1;
    int y2 = HEIGHT - 1;
    for (int x = x1; x <= x2; x++) {
        int y = (y2 - y1) * (x - x1) / (x2 - x1) + y1;
        set_pixel(image, x, y, (Color) {0, 255, 0});
    }

    // Save the image
    save_image(image, "image.ppm");

    free_image(image);

    return 0;
}