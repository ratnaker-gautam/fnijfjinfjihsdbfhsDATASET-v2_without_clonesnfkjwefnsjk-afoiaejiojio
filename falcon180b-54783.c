//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 24

typedef struct {
    int x, y;
    char ch;
    int color;
} Pixel;

void draw_pixel(Pixel *p, Pixel *buf, int width, int height) {
    if (p->x >= 0 && p->x < width && p->y >= 0 && p->y < height) {
        buf[p->y * width + p->x] = *p;
    }
}

void draw_text(const char *text, Pixel *buf, int width, int height, int color) {
    int x = 0, y = 0;
    for (int i = 0; text[i]!= '\0'; i++) {
        char ch = text[i];
        if (ch == '\n') {
            x = 0;
            y++;
        } else {
            Pixel p = {x, y, ch, color};
            draw_pixel(&p, buf, width, height);
            x++;
        }
    }
}

void print_buffer(const Pixel *buf, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            Pixel p = buf[y * width + x];
            printf("%c", p.ch);
            if (p.color!= -1) {
                printf("\033[38;5;%dm", p.color + 1);
            }
        }
        printf("\n");
    }
}

int main() {
    const char *text = "Hello, world!";
    Pixel *buf = calloc(MAX_WIDTH * MAX_HEIGHT, sizeof(Pixel));
    int width = strlen(text) * 8;
    int height = 1;
    int max_width = MAX_WIDTH;

    if (width > max_width) {
        height = (int)ceil((double)width / max_width);
        width = max_width;
    }

    draw_text(text, buf, width, height, -1);
    print_buffer(buf, width, height);

    return 0;
}