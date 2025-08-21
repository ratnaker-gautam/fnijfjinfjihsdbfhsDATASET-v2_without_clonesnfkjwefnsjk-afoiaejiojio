//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    unsigned char r, g, b;
} Color;

typedef struct {
    Color data[WIDTH * HEIGHT];
} Image;

void init_image(Image *image) {
    memset(image->data, 0, sizeof(image->data));
}

void set_pixel(Image *image, int x, int y, Color color) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }

    image->data[x + y * WIDTH] = color;
}

Color get_pixel(Image *image, int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return (Color) {0, 0, 0};
    }

    return image->data[x + y * WIDTH];
}

void draw_line(Image *image, int x0, int y0, int x1, int y1, Color color) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = (dx>dy ? dx : -dy)/2, e2;

    while (1) {
        set_pixel(image, x0, y0, color);
        if (x0 == x1 && y0 == y1) break;
        e2 = err;
        if (e2 > -dx) { err -= dy; x0 += sx; }
        if (e2 < dy) { err += dx; y0 += sy; }
    }
}

void draw_circle(Image *image, int x0, int y0, int radius, Color color) {
    int x = radius, y = 0;
    int err = 0;

    while (x >= y) {
        set_pixel(image, x0 + x, y0 + y, color);
        set_pixel(image, x0 - x, y0 + y, color);
        set_pixel(image, x0 + x, y0 - y, color);
        set_pixel(image, x0 - x, y0 - y, color);
        set_pixel(image, x0 + y, y0 + x, color);
        set_pixel(image, x0 - y, y0 + x, color);
        set_pixel(image, x0 + y, y0 - x, color);
        set_pixel(image, x0 - y, y0 - x, color);

        y++;
        err += 1 + 2*y;
        if (2*(err - x) + 1 > 0) {
            x--;
            err -= 1 - 2*x;
        }
    }
}

void draw_rectangle(Image *image, int x0, int y0, int width, int height, Color color) {
    for (int i = 0; i < width; i++) {
        set_pixel(image, x0 + i, y0, color);
        set_pixel(image, x0 + i, y0 + height - 1, color);
    }

    for (int i = 0; i < height; i++) {
        set_pixel(image, x0, y0 + i, color);
        set_pixel(image, x0 + width - 1, y0 + i, color);
    }
}

void draw_triangle(Image *image, int x0, int y0, int x1, int y1, int x2, int y2, Color color) {
    draw_line(image, x0, y0, x1, y1, color);
    draw_line(image, x1, y1, x2, y2, color);
    draw_line(image, x2, y2, x0, y0, color);
}

void draw_star(Image *image, int x0, int y0, int radius, Color color) {
    double angle = 0;
    double step = 2 * M_PI / 5;

    for (int i = 0; i < 5; i++) {
        double x1 = x0 + radius * cos(angle);
        double y1 = y0 + radius * sin(angle);
        double x2 = x0 + radius * 0.5 * cos(angle + step / 2);
        double y2 = y0 + radius * 0.5 * sin(angle + step / 2);
        draw_line(image, x1, y1, x2, y2, color);
        angle += step;
    }
}

void draw_tree(Image *image, int x0, int y0, int height, Color color) {
    draw_rectangle(image, x0 - 10, y0, 20, height, color);
    draw_triangle(image, x0 - 20, y0 + height, x0 + 20, y0 + height, x0, y0 + height - 40, color);
}

void draw_scene(Image *image) {
     init_image(image);

    //Sky
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            if (y < HEIGHT/2) {
                set_pixel(image, x, y, (Color) {135, 206, 250});
            } else {
                set_pixel(image, x, y, (Color) {255, 255, 255});
            }
        }
    }

    //Grass
    for (int x = 0; x < WIDTH; x++) {
        for (int y = HEIGHT/2; y < HEIGHT; y++) {
                set_pixel(image, x, y, (Color) {124, 252, 0});
        }
    }

    //Sun
    draw_circle(image, WIDTH - 100, 100, 50, (Color) {255, 255, 0});

    //Clouds
    draw_circle(image, 200, 150, 30, (Color) {255, 255, 255});
    draw_circle(image, 300, 120, 20, (Color) {255, 255, 255});
    draw_circle(image, 400, 100, 15, (Color) {255, 255, 255});

    //Trees
    draw_tree(image, 100, HEIGHT/2, 100, (Color) {0, 100, 0});
    draw_tree(image, 300, HEIGHT/2, 120, (Color) {0, 100, 0});
    draw_tree(image, 500, HEIGHT/2, 90, (Color) {0, 100, 0});
}

int main() {
    Image image;

    draw_scene(&image);

    // Write the image to a PPM file
    FILE *fp = fopen("image.ppm", "wb");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image.data, sizeof(Color), WIDTH * HEIGHT, fp);
    fclose(fp);

    return 0;
}