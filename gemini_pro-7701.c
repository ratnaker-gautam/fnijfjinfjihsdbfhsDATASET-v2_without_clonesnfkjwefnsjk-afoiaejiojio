//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Pixel art canvas dimensions
#define WIDTH 64
#define HEIGHT 32

// Color palette
#define BLACK 0x000000
#define WHITE 0xFFFFFF
#define RED 0xFF0000
#define GREEN 0x00FF00
#define BLUE 0x0000FF

// Pixel art data structure
typedef struct {
    unsigned char data[WIDTH * HEIGHT];
} PixelArt;

// Create a new pixel art canvas
PixelArt* create_canvas() {
    PixelArt* canvas = malloc(sizeof(PixelArt));
    if (canvas == NULL) {
        return NULL;
    }
    memset(canvas->data, BLACK, WIDTH * HEIGHT);
    return canvas;
}

// Destroy a pixel art canvas
void destroy_canvas(PixelArt* canvas) {
    free(canvas);
}

// Set a pixel on the canvas
void set_pixel(PixelArt* canvas, int x, int y, unsigned int color) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }
    canvas->data[y * WIDTH + x] = color;
}

// Get a pixel from the canvas
unsigned int get_pixel(PixelArt* canvas, int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return BLACK;
    }
    return canvas->data[y * WIDTH + x];
}

// Draw a line on the canvas
void draw_line(PixelArt* canvas, int x1, int y1, int x2, int y2, unsigned int color) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = x1 < x2 ? 1 : -1;
    int sy = y1 < y2 ? 1 : -1;
    int err = dx - dy;

    while (1) {
        set_pixel(canvas, x1, y1, color);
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

// Draw a circle on the canvas
void draw_circle(PixelArt* canvas, int x, int y, int radius, unsigned int color) {
    int x0 = x;
    int y0 = y;
    int r = radius;
    int f = 1 - r;

    while (x0 <= y0) {
        set_pixel(canvas, x + x0, y - y0, color);
        set_pixel(canvas, x - x0, y - y0, color);
        set_pixel(canvas, x + y0, y - x0, color);
        set_pixel(canvas, x - y0, y - x0, color);
        set_pixel(canvas, x + x0, y + y0, color);
        set_pixel(canvas, x - x0, y + y0, color);
        set_pixel(canvas, x + y0, y + x0, color);
        set_pixel(canvas, x - y0, y + x0, color);

        if (f >= 0) {
            y0--;
            f += 2 + 4 * (x0 - y0);
        }
        x0++;
    }
}

// Draw a filled rectangle on the canvas
void draw_filled_rect(PixelArt* canvas, int x1, int y1, int x2, int y2, unsigned int color) {
    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            set_pixel(canvas, x, y, color);
        }
    }
}

// Draw an ASCII representation of the pixel art on the console
void print_ascii_art(PixelArt* canvas) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            unsigned int color = get_pixel(canvas, x, y);
            printf("%c", color == BLACK ? ' ' : '*');
        }
        printf("\n");
    }
}

// Save the pixel art to a PPM file
void save_ppm(PixelArt* canvas, const char* filename) {
    FILE* f = fopen(filename, "wb");
    if (f == NULL) {
        return;
    }

    fprintf(f, "P6\n");
    fprintf(f, "%d %d\n", WIDTH, HEIGHT);
    fprintf(f, "255\n");

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            unsigned int color = get_pixel(canvas, x, y);
            fputc(color >> 16, f);
            fputc(color >> 8, f);
            fputc(color, f);
        }
    }

    fclose(f);
}

// Main function
int main() {
    // Create a new pixel art canvas
    PixelArt* canvas = create_canvas();
    if (canvas == NULL) {
        return 1;
    }

    // Draw some pixel art on the canvas
    draw_line(canvas, 0, 0, WIDTH - 1, HEIGHT - 1, WHITE);
    draw_circle(canvas, WIDTH / 2, HEIGHT / 2, 10, RED);
    draw_filled_rect(canvas, 10, 10, 20, 20, GREEN);

    // Print the ASCII representation of the pixel art on the console
    print_ascii_art(canvas);

    // Save the pixel art to a PPM file
    save_ppm(canvas, "pixel_art.ppm");

    // Destroy the pixel art canvas
    destroy_canvas(canvas);

    return 0;
}