//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WIDTH 40
#define HEIGHT 10

typedef struct {
    int x, y;
} point;

void print_char(char c) {
    switch (c) {
        case '.': printf("   "); break;
        case '*': printf("  *"); break;
        case 'o': printf(" o"); break;
        case 'x': printf(" x"); break;
        case '+': printf(" +"); break;
        case '-': printf(" -"); break;
        case '|': printf(" |"); break;
        default: printf(" %c", c);
    }
}

void print_pixel(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
    point p = {x, y};
    printf("\033[%d;%dH", y + 1, x + 1);
    print_char('*');
}

void draw_line(int x0, int y0, int x1, int y1) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx > dy ? dx / 2 : dy / 2;

    print_pixel(x0, y0);

    while (x0 != x1 || y0 != y1) {
        print_pixel(x0, y0);
        if (err > -dx) {
            err -= dx;
            x0 += sx;
        }
        if (err > -dy) {
            err -= dy;
            y0 += sy;
        }
    }
}

void draw_text(const char *text, int x, int y) {
    int len = strlen(text);
    for (int i = 0; i < len; ++i) {
        char c = text[i];
        if (isspace(c)) continue;
        int asc = (int)c;
        if (asc >= 33 && asc <= 126) {
            print_pixel(x + i, y);
            print_char(asc);
        }
    }
}

int main() {
    char text[] = "Hello, World!";
    draw_line(1, 1, WIDTH, HEIGHT);
    draw_text(text, 1, 2);
    printf("\033[%d;%dH", 1, WIDTH + 1);
    print_char('x');
    return 0;
}