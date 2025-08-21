//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

void print_board(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void update_board(char board[HEIGHT][WIDTH]) {
    char new_board[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = 0;
            for (int x = -1; x <= 1; x++) {
                for (int y = -1; y <= 1; y++) {
                    if (x == 0 && y == 0) continue;
                    if (i + x < 0 || i + x >= HEIGHT || j + y < 0 || j + y >= WIDTH) continue;
                    if (board[i + x][j + y] == '*') alive_neighbors++;
                }
            }

            if (board[i][j] == '*') {
                if (alive_neighbors < 2) new_board[i][j] = '.';
                else if (alive_neighbors > 3) new_board[i][j] = '.';
                else new_board[i][j] = '*';
            } else {
                if (alive_neighbors == 3) new_board[i][j] = '*';
                else new_board[i][j] = '.';
            }
        }
    }

    memcpy(board, new_board, sizeof(new_board));
}

int main() {
    srand(time(NULL));

    char board[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 2 == 0) board[i][j] = '*';
            else board[i][j] = '.';
        }
    }

    for (int i = 0; i < 100; i++) {
        update_board(board);
        print_board(board);
    }

    return 0;
}