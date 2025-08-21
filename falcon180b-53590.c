//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define CELL_SIZE 5
#define BORDER_SIZE 5
#define MAX_ITERATIONS 100
#define MAX_NEIGHBORS 8

void draw_board(int board[WIDTH][HEIGHT]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (board[x][y]) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void count_neighbors(int board[WIDTH][HEIGHT], int x, int y, int neighbors[MAX_NEIGHBORS]) {
    int count = 0;
    for (int i = 0; i < MAX_NEIGHBORS; i++) {
        int nx = x - 1 + (i / 3);
        int ny = y - 1 + (i % 3);
        if (nx >= 0 && ny >= 0 && nx < WIDTH && ny < HEIGHT && board[nx][ny]) {
            neighbors[count++] = 1;
        } else {
            neighbors[count++] = 0;
        }
    }
}

void next_generation(int board[WIDTH][HEIGHT], int new_board[WIDTH][HEIGHT]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors[MAX_NEIGHBORS];
            count_neighbors(board, x, y, neighbors);
            int alive_neighbors = 0;
            for (int i = 0; i < MAX_NEIGHBORS; i++) {
                if (neighbors[i]) {
                    alive_neighbors++;
                }
            }
            if (board[x][y]) {
                if (alive_neighbors < 2) {
                    new_board[x][y] = 0;
                } else if (alive_neighbors > 3) {
                    new_board[x][y] = 0;
                } else {
                    new_board[x][y] = 1;
                }
            } else {
                if (alive_neighbors == 3) {
                    new_board[x][y] = 1;
                }
            }
        }
    }
}

void game_of_life(int board[WIDTH][HEIGHT], int iterations) {
    int new_board[WIDTH][HEIGHT];
    for (int i = 0; i < iterations; i++) {
        next_generation(board, new_board);
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                board[x][y] = new_board[x][y];
            }
        }
        draw_board(board);
        usleep(100000); // sleep for 100ms
    }
}

int main() {
    srand(time(NULL));
    int board[WIDTH][HEIGHT];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[x][y] = rand() % 2;
        }
    }
    game_of_life(board, MAX_ITERATIONS);
    return 0;
}