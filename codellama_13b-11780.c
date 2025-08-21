//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100
#define DELAY 100

typedef struct {
    int alive;
    int x;
    int y;
} Cell;

void print_board(Cell board[WIDTH][HEIGHT]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (board[x][y].alive) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_board(Cell board[WIDTH][HEIGHT]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int alive_neighbors = 0;
            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    if (dx == 0 && dy == 0) continue;
                    int nx = x + dx;
                    int ny = y + dy;
                    if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                        alive_neighbors += board[nx][ny].alive;
                    }
                }
            }
            if (board[x][y].alive) {
                if (alive_neighbors < 2) {
                    board[x][y].alive = 0;
                } else if (alive_neighbors > 3) {
                    board[x][y].alive = 0;
                }
            } else {
                if (alive_neighbors == 3) {
                    board[x][y].alive = 1;
                }
            }
        }
    }
}

void run_game(Cell board[WIDTH][HEIGHT]) {
    while (1) {
        print_board(board);
        update_board(board);
        sleep(DELAY);
    }
}

int main() {
    Cell board[WIDTH][HEIGHT];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[x][y].alive = 0;
        }
    }
    board[WIDTH/2][HEIGHT/2].alive = 1;
    run_game(board);
    return 0;
}