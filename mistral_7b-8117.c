//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define WIDTH 64
#define HEIGHT 64

bool alive(int x, int y, int **board) {
    return board[x][y];
}

void set_alive(int x, int y, int **board) {
    board[x][y] = true;
}

void evolve(int **board) {
    int new_board[WIDTH][HEIGHT];

    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            int alive_neighbors = 0;

            for (int i = x - 1; i <= x + 1; i++) {
                for (int j = y - 1; j <= y + 1; j++) {
                    if (i < 0 || i >= WIDTH || j < 0 || j >= HEIGHT) continue;
                    if (alive(i, j, board)) alive_neighbors++;
                }
            }

            if (alive(x, y, board)) {
                if (alive_neighbors < 2 || alive_neighbors > 3)
                    new_board[x][y] = false;
                else
                    new_board[x][y] = true;
            } else {
                if (alive_neighbors == 3)
                    new_board[x][y] = true;
            }
        }
    }

    for (int x = 0; x < WIDTH; x++)
        for (int y = 0; y < HEIGHT; y++)
            board[x][y] = new_board[x][y];
}

int main() {
    int board[WIDTH][HEIGHT];

    for (int x = 0; x < WIDTH; x++)
        for (int y = 0; y < HEIGHT; y++)
            board[x][y] = false;

    int width, height, x, y;

    printf("Enter width and height: ");
    scanf("%d %d", &width, &height);

    printf("Enter initial live cells' coordinates (x y): ");
    scanf("%d %d", &x, &y);

    set_alive(x, y, board);

    for (int i = 0; i < 5; i++) {
        printf("\nIteration %d:\n", i);
        print_board(board);
        evolve(board);
    }

    return 0;
}

void print_board(int **board) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++)
            printf(alive(x, y, board) ? "#" : ".");
        printf("\n");
    }
}