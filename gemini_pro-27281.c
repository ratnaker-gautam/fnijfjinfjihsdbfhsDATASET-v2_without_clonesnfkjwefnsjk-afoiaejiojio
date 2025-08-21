//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH  100
#define MAX_HEIGHT 100

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} RGB;

typedef struct {
    int width;
    int height;
    RGB pixels[MAX_WIDTH][MAX_HEIGHT];
} Image;

Image* create_image(int width, int height) {
    Image* image = malloc(sizeof(Image));
    image->width = width;
    image->height = height;
    memset(image->pixels, 0, sizeof(image->pixels));
    return image;
}

void destroy_image(Image* image) {
    free(image);
}

void set_pixel(Image* image, int x, int y, RGB color) {
    if (x < 0 || x >= image->width || y < 0 || y >= image->height) {
        return;
    }
    image->pixels[x][y] = color;
}

RGB get_pixel(Image* image, int x, int y) {
    if (x < 0 || x >= image->width || y < 0 || y >= image->height) {
        return (RGB){0, 0, 0};
    }
    return image->pixels[x][y];
}

void draw_line(Image* image, int x1, int y1, int x2, int y2, RGB color) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;
    while (1) {
        set_pixel(image, x1, y1, color);
        if (x1 == x2 && y1 == y2) {
            break;
        }
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

void draw_circle(Image* image, int x0, int y0, int radius, RGB color) {
    int x = 0;
    int y = radius;
    int dp = 1 - radius;
    while (y >= 0) {
        set_pixel(image, x0 + x, y0 + y, color);
        set_pixel(image, x0 - x, y0 + y, color);
        set_pixel(image, x0 + x, y0 - y, color);
        set_pixel(image, x0 - x, y0 - y, color);
        set_pixel(image, x0 + y, y0 + x, color);
        set_pixel(image, x0 - y, y0 + x, color);
        set_pixel(image, x0 + y, y0 - x, color);
        set_pixel(image, x0 - y, y0 - x, color);
        if (dp <= 0) {
            dp += 2 * x + 3;
        } else {
            dp += 2 * x - 2 * y + 5;
            y--;
        }
        x++;
    }
}

void draw_rectangle(Image* image, int x1, int y1, int x2, int y2, RGB color) {
    draw_line(image, x1, y1, x2, y1, color);
    draw_line(image, x2, y1, x2, y2, color);
    draw_line(image, x2, y2, x1, y2, color);
    draw_line(image, x1, y2, x1, y1, color);
}

void draw_triangle(Image* image, int x1, int y1, int x2, int y2, int x3, int y3, RGB color) {
    draw_line(image, x1, y1, x2, y2, color);
    draw_line(image, x2, y2, x3, y3, color);
    draw_line(image, x3, y3, x1, y1, color);
}

void draw_text(Image* image, int x, int y, const char* text, RGB color) {
    int i;
    for (i = 0; text[i] != '\0'; i++) {
        draw_character(image, x + i * 8, y, text[i], color);
    }
}

void draw_character(Image* image, int x, int y, char character, RGB color) {
    // TODO: Implement this function
}

void save_image(Image* image, const char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("fopen");
        return;
    }
    fprintf(fp, "P3\n");
    fprintf(fp, "%d %d\n", image->width, image->height);
    fprintf(fp, "255\n");
    int x, y;
    for (y = 0; y < image->height; y++) {
        for (x = 0; x < image->width; x++) {
            RGB color = get_pixel(image, x, y);
            fprintf(fp, "%d %d %d ", color.r, color.g, color.b);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
}

int main(int argc, char** argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Image* image = create_image(500, 500);

    draw_line(image, 0, 0, 500, 500, (RGB){255, 0, 0});
    draw_line(image, 500, 0, 0, 500, (RGB){0, 255, 0});
    draw_circle(image, 250, 250, 100, (RGB){0, 0, 255});
    draw_rectangle(image, 100, 100, 200, 200, (RGB){255, 255, 0});
    draw_triangle(image, 100, 100, 200, 100, 150, 200, (RGB){0, 255, 255});
    draw_text(image, 100, 100, "Hello world!", (RGB){255, 255, 255});

    save_image(image, argv[1]);
    destroy_image(image);

    return 0;
}