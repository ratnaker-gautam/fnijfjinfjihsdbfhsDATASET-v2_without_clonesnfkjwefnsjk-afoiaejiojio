//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25
#define ALIVE 1
#define DEAD 0

void print_board(int board[WIDTH][HEIGHT]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (board[x][y] == ALIVE) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int board[WIDTH][HEIGHT], int x, int y) {
    int neighbors = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) {
                continue;
            }
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                if (board[nx][ny] == ALIVE) {
                    neighbors++;
                }
            }
        }
    }
    return neighbors;
}

void update_board(int board[WIDTH][HEIGHT]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = count_neighbors(board, x, y);
            if (board[x][y] == ALIVE) {
                if (neighbors < 2 || neighbors > 3) {
                    board[x][y] = DEAD;
                }
            } else {
                if (neighbors == 3) {
                    board[x][y] = ALIVE;
                }
            }
        }
    }
}

int main() {
    int board[WIDTH][HEIGHT] = {0};
    srand(time(NULL));
    for (int i = 0; i < WIDTH * HEIGHT / 4; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        board[x][y] = ALIVE;
    }
    print_board(board);
    printf("\n");
    for (int i = 0; i < 10; i++) {
        update_board(board);
        print_board(board);
        printf("\n");
    }
    return 0;
}