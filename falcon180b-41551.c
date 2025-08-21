//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100
#define MAX_TEXT_LENGTH 1000

typedef struct {
    char *text;
    int width;
    int height;
    int font_size;
    int border;
} TextToAsciiArtOptions;

typedef struct {
    int x;
    int y;
    char c;
    int color;
} Cell;

void print_text(Cell *screen, int width, int height, char *text, int font_size, int border) {
    int x = border;
    int y = border;
    for (int i = 0; i < strlen(text); i++) {
        char c = toupper(text[i]);
        if (c == '\n') {
            x = border;
            y += font_size;
        } else {
            Cell cell = {x, y, c, 0};
            place_cell(screen, width, height, &cell);
            x += font_size;
        }
    }
}

void place_cell(Cell *screen, int width, int height, Cell *cell) {
    if (cell->x >= 0 && cell->x < width && cell->y >= 0 && cell->y < height) {
        screen[cell->y * width + cell->x] = *cell;
    }
}

void draw_ascii_art(Cell *screen, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            printf("%c", screen[y * width + x].c);
        }
        printf("\n");
    }
}

int main() {
    TextToAsciiArtOptions options = {.text = "Hello, World!",.width = 50,.height = 10,.font_size = 5,.border = 2};
    Cell *screen = malloc(options.width * options.height * sizeof(Cell));
    memset(screen, 0, options.width * options.height * sizeof(Cell));

    print_text(screen, options.width, options.height, options.text, options.font_size, options.border);

    draw_ascii_art(screen, options.width, options.height);

    free(screen);

    return 0;
}