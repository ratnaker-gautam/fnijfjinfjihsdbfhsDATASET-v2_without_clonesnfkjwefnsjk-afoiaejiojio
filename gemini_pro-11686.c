//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH  80
#define HEIGHT 25

char grid[HEIGHT][WIDTH];
int  dirs[8][2] = {
    {-1, -1}, {-1,  0}, {-1,  1},
    { 0, -1},          { 0,  1},
    { 1, -1}, { 1,  0}, { 1,  1}
};

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

void fill(int x, int y, char c) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }
    if (grid[y][x] != ' ') {
        return;
    }

    grid[y][x] = c;

    for (int i = 0; i < 8; i++) {
        fill(x + dirs[i][0], y + dirs[i][1], c);
    }
}

int main() {
    init_grid();

    char *text = "Hello, world!";
    int len = strlen(text);
    int x = WIDTH / 2 - len / 2;
    int y = HEIGHT / 2;

    for (int i = 0; i < len; i++) {
        fill(x + i, y, text[i]);
    }

    print_grid();

    return 0;
}