//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 10
#define ASCII_ART_CHARS " .:+*@%#!$&/()=<>,-_"

typedef struct {
    int x, y;
} pixel;

void convert_pixel_to_ascii(pixel p, char *ascii_art) {
    int row = p.y / HEIGHT, col = p.x / WIDTH;
    int index = row * WIDTH + col;

    ascii_art[p.y * WIDTH + p.x] = ASCII_ART_CHARS[index % (sizeof(ASCII_ART_CHARS) / 1)];
}

void draw_line(int x1, int y1, int x2, int y2, char *ascii_art) {
    int steep = abs(y2 - y1) > abs(x2 - x1);

    if (steep) {
        int temp = x1;
        x1 = y1;
        y1 = temp;

        int temp2 = x2;
        x2 = y2;
        y2 = temp2;
    }

    if (x1 > x2) {
        int temp = x1;
        x1 = x2;
        x2 = temp;
    }

    for (int x = x1; x <= x2; x++) {
        int y = y1 + (y2 - y1) * (x - x1) / (x2 - x1);
        convert_pixel_to_ascii((pixel){.x = x, .y = y}, ascii_art);
    }
}

void draw_rectangle(int x, int y, int width, int height, char *ascii_art) {
    for (int i = 0; i < height; i++) {
        draw_line(x, y + i, x + width - 1, y + i, ascii_art);
    }
    for (int i = 0; i < width; i++) {
        draw_line(x + i, y, x + i, y + height - 1, ascii_art);
    }
}

int main() {
    char ascii_art[HEIGHT][WIDTH];
    memset(ascii_art, ' ', sizeof(ascii_art));

    draw_rectangle(1, 1, WIDTH, HEIGHT, ascii_art);

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(ascii_art[i][j]);
        }
        putchar('\n');
    }

    return 0;
}