//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 31

typedef struct {
    int x;
    int y;
} Point;

void print_board(bool board[WIDTH][HEIGHT]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            printf(board[x][y] ? "#" : ".");
        }
        printf("\n");
    }
}

int live_neighbors(bool board[WIDTH][HEIGHT], int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; ++i) {
        for (int j = y - 1; j <= y + 1; ++j) {
            if (i == x && j == y)
                continue;
            if (i < 0 || j < 0 || i >= WIDTH || j >= HEIGHT)
                continue;
            count += board[i][j];
        }
    }
    return count;
}

void next_generation(bool board[WIDTH][HEIGHT]) {
    bool new_board[WIDTH][HEIGHT];
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            int neighbors = live_neighbors(board, x, y);
            new_board[x][y] = (neighbors == 3 || (neighbors == 2 && board[x][y]));
        }
    }
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            board[x][y] = new_board[x][y];
        }
    }
}

void randomize_board(bool board[WIDTH][HEIGHT]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            board[x][y] = rand() % 2;
        }
    }
}

int main() {
    srand(time(NULL));

    bool board[WIDTH][HEIGHT];
    randomize_board(board);

    printf("Initial state:\n");
    print_board(board);

    for (int i = 0; i < 10; ++i) {
        next_generation(board);
        printf("\nGeneration %d:\n", i);
        print_board(board);
        sleep(1);
    }

    return 0;
}