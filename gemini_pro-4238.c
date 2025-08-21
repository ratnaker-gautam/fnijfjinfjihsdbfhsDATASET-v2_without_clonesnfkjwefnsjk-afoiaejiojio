//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 640
#define HEIGHT 480
#define MAX_COLORS 256

typedef struct {
    unsigned char r, g, b;
} Color;

typedef struct {
    Color pixels[WIDTH][HEIGHT];
} Image;

Image image;

void init_image() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image.pixels[i][j].r = 0;
            image.pixels[i][j].g = 0;
            image.pixels[i][j].b = 0;
        }
    }
}

void set_pixel(int x, int y, Color color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        image.pixels[x][y] = color;
    }
}

Color get_pixel(int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        return image.pixels[x][y];
    } else {
        return (Color) {0, 0, 0};
    }
}

void save_image(char *filename) {
    FILE *fp = fopen(filename, "w");
    fprintf(fp, "P3\n%d %d\n%d\n", WIDTH, HEIGHT, MAX_COLORS);
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fprintf(fp, "%d %d %d ", image.pixels[i][j].r, image.pixels[i][j].g, image.pixels[i][j].b);
        }
    }
    fclose(fp);
}

int main() {
    init_image();

    // Draw a line
    for (int i = 0; i < WIDTH; i++) {
        set_pixel(i, HEIGHT / 2, (Color) {255, 0, 0});
    }

    // Draw a circle
    int radius = 100;
    int center_x = WIDTH / 2;
    int center_y = HEIGHT / 2;
    for (int i = center_x - radius; i <= center_x + radius; i++) {
        for (int j = center_y - radius; j <= center_y + radius; j++) {
            if ((i - center_x) * (i - center_x) + (j - center_y) * (j - center_y) <= radius * radius) {
                set_pixel(i, j, (Color) {0, 255, 0});
            }
        }
    }

    // Save the image
    save_image("image.ppm");

    return 0;
}