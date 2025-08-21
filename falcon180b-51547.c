//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH 80

typedef struct {
    int x, y;
    char c;
    int color;
} pixel;

void draw_pixel(pixel *screen, int x, int y, char c, int color) {
    if (x >= 0 && x < MAX_WIDTH && y >= 0 && y < 24) {
        screen[y * MAX_WIDTH + x].c = c;
        screen[y * MAX_WIDTH + x].color = color;
    }
}

void draw_text(pixel *screen, char *text, int x, int y, int color) {
    int i = 0;
    while (text[i]) {
        draw_pixel(screen, x + i * 8, y, text[i], color);
        i++;
    }
}

void clear_screen(pixel *screen) {
    memset(screen, 0, sizeof(pixel) * 24 * MAX_WIDTH);
}

void print_screen(pixel *screen) {
    int i, j;
    for (i = 0; i < 24; i++) {
        for (j = 0; j < MAX_WIDTH; j++) {
            if (screen[i * MAX_WIDTH + j].c) {
                printf("%c", screen[i * MAX_WIDTH + j].c);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    pixel screen[24 * MAX_WIDTH];
    clear_screen(screen);

    int x = rand() % MAX_WIDTH;
    int y = rand() % 24;

    char *text = "Happy ASCII art generator!";
    int color = rand() % 8 + 1;

    draw_text(screen, text, x, y, color);

    print_screen(screen);

    return 0;
}