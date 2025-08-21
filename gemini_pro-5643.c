//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

char *screen[HEIGHT][WIDTH];
char *charset[] = {
    " .,-.  ",
    " |   |  ",
    " |   |  ",
    " .--.  "
};

void init_screen() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = ' ';
        }
    }
}

void render_char(int x, int y, char c) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 7; j++) {
            if (charset[i][j] == c) {
                screen[y + i][x + j] = '█';
            }
        }
    }
}

void render_text(int x, int y, char *text) {
    for (int i = 0; i < strlen(text); i++) {
        render_char(x + i * 7, y, text[i]);
    }
}

void print_screen() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", screen[y][x]);
        }
        printf("\n");
    }
}

int main() {
    init_screen();
    render_text(10, 10, "Hello, world!");
    print_screen();
    return 0;
}