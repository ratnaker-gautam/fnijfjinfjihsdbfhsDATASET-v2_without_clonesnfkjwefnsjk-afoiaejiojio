//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 21
#define HEIGHT 11
#define CELL(x, y) ((WIDTH * y) + x)

typedef struct { int state; int x, y; } cell;

void print_board(cell board[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf(board[j][i].state ? "#" : ".");
        }
        printf("\n");
    }
}

void set_cell_state(cell board[WIDTH][HEIGHT], int x, int y, int state) {
    board[x][y].state = state;
}

int count_neighbors(cell board[WIDTH][HEIGHT], int x, int y) {
    int count = 0;
    int i, j;

    for (i = x - 1; i <= x + 1; i++) {
        for (j = y - 1; j <= y + 1; j++) {
            if ((i == x && j == y) || (i < 0 || i >= WIDTH || j < 0 || j >= HEIGHT))
                continue;
            count += board[i][j].state;
        }
    }

    return count;
}

void next_generation(cell board[WIDTH][HEIGHT]) {
    int i, j;
    cell new_board[WIDTH][HEIGHT];

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(board, j, i);
            new_board[j][i].x = j;
            new_board[j][i].y = i;
            new_board[j][i].state = (neighbors == 3 || (neighbors == 2 && board[j][i].state));
        }
    }

    for (i = 0; i < WIDTH; i++)
        for (j = 0; j < HEIGHT; j++)
            board[i][j] = new_board[i][j];
}

int main() {
    srand(time(NULL));
    cell board[WIDTH][HEIGHT];

    int x, y;

    set_cell_state(board, WIDTH / 2, HEIGHT / 2, 1);

    for (int i = 0; i < 10; i++) {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
        set_cell_state(board, x, y, 1);
    }

    printf("Generation 0:\n");
    print_board(board);

    for (int g = 1; g <= 20; g++) {
        next_generation(board);
        printf("\nGeneration %d:\n", g);
        print_board(board);
    }

    return 0;
}