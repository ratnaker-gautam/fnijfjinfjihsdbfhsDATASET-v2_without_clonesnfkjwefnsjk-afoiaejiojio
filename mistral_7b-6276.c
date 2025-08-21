//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: realistic
#include <stdio.h>
#include <string.h>

#define WIDTH 41
#define HEIGHT 6

typedef struct {
    char symbol;
    int x, y;
} Position;

void print_symbol(Position pos, char symbol) {
    int row = pos.y / 2, col = pos.x;
    if (col < 0 || col >= WIDTH || row < 0 || row >= HEIGHT)
        return;

    printf("\033[%d;%dH%c", HEIGHT + row, col, symbol);
}

void print_star(Position pos) {
    print_symbol(pos, '*');
}

void print_space(Position pos) {
    print_symbol(pos, ' ');
}

void print_line(int line) {
    Position start, end;
    int i;

    start.x = 0;
    start.y = line;
    end.x = WIDTH;
    end.y = line;

    for (i = 0; i < WIDTH; i++) {
        if (i == start.x || i == end.x - 1)
            print_star(start);
        else {
            start.x++;
            print_space(start);
        }
    }
}

void print_pyramid(void) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 ||
                (j == 0 && i != 0) ||
                (j == WIDTH - 1 && i != HEIGHT - 1) ||
                (j > 0 && j < WIDTH - 1 && i > 0 && i < HEIGHT - 1 &&
                    (j % 2 == 0 || i % 2 == 0))) {
                print_star((Position){j, i});
            } else {
                print_space((Position){j, i});
            }
        }
        printf("\n");
    }
}

int main(void) {
    printf("\033[2J"); // Clear the console
    print_pyramid();

    return 0;
}