//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25

struct pixel {
    int x;
    int y;
    char c;
};

void draw_pixel(struct pixel p) {
    printf("%c", p.c);
}

void draw_line(int x1, int y1, int x2, int y2, char c) {
    struct pixel p1 = {x1, y1, c};
    struct pixel p2 = {x2, y2, c};

    if (p1.x == p2.x) {
        for (int i = p1.x; i <= p2.x; i++) {
            draw_pixel(p1);
        }
    } else if (p1.y == p2.y) {
        for (int i = p1.y; i <= p2.y; i++) {
            draw_pixel(p1);
        }
    } else {
        int dx = p2.x - p1.x;
        int dy = p2.y - p1.y;
        int sx = p1.x < p2.x? 1 : -1;
        int sy = p1.y < p2.y? 1 : -1;

        for (int i = 0; i <= dx; i++) {
            draw_pixel(p1);
            p1.x += sx;
            p1.y += (dy * sx) / dx;
        }
    }
}

void draw_rectangle(int x, int y, int w, int h, char c) {
    draw_line(x, y, x + w - 1, y, c);
    draw_line(x, y, x, y + h - 1, c);
    draw_line(x + w - 1, y, x + w - 1, y + h - 1, c);
    draw_line(x, y + h - 1, x + w - 1, y + h - 1, c);
}

void draw_text(char* text, int x, int y) {
    while (*text!= '\0') {
        draw_rectangle(x, y, 8, 12, *text);
        x += 8;
        text++;
    }
}

int main() {
    char* text = "Hello, World!";
    int x = (MAX_WIDTH - strlen(text) * 8) / 2;
    int y = (MAX_HEIGHT - 12) / 2;

    draw_text(text, x, y);

    return 0;
}