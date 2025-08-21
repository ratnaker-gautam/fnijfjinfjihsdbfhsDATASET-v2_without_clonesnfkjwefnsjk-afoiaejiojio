//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

#define DEGREE 3
#define RADIUS 100
#define COLORS 7
#define BG_COLOR 38

void draw_tree(int x, int y, int depth);
void draw_leaf(int x, int y, int depth);
void draw_node(int x, int y, int depth, int color);
void set_color(int color);

int main() {
    set_color(BG_COLOR);
    draw_tree(RADIUS, RADIUS, DEGREE);
    return 0;
}

void set_color(int color) {
    printf("\033[38;5;%dm", color);
}

void draw_tree(int x, int y, int depth) {
    if (depth == 0) {
        draw_leaf(x, y, depth);
        return;
    }

    draw_node(x, y, depth, depth % 2 ? 34 : 42);

    for (int i = 0; i < DEGREE; i++) {
        draw_tree(x + i * RADIUS, y, depth - 1);
    }
}

void draw_leaf(int x, int y, int depth) {
    printf("%c", depth % 2 ? '(' : ')');
    set_color(38);
    printf("🌱");
    set_color(42);
    printf(" %d", depth);
}

void draw_node(int x, int y, int depth, int color) {
    set_color(color);
    printf("🌲");
    for (int i = 0; i < DEGREE; i++) {
        draw_tree(x + i * RADIUS, y, depth - 1);
    }
}