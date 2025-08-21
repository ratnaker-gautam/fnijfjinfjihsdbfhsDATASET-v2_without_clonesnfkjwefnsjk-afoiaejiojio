//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 50
#define HEIGHT 30
#define NEIGHBORS 8

void init_board(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2; // Initialize with random 0s and 1s
        }
    }
}

void print_board(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j] + '0');
        }
        printf("\n");
    }
}

void next_generation(char board[HEIGHT][WIDTH]) {
    char new_board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((k!= 0 || l!= 0) && (i + k >= 0 && i + k < HEIGHT) && (j + l >= 0 && j + l < WIDTH)) {
                        alive_neighbors += board[i + k][j + l];
                    }
                }
            }
            if (board[i][j] == 1 && (alive_neighbors < 2 || alive_neighbors > 3)) {
                new_board[i][j] = 0;
            } else if (board[i][j] == 0 && alive_neighbors == 3) {
                new_board[i][j] = 1;
            } else {
                new_board[i][j] = board[i][j];
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    char board[HEIGHT][WIDTH];
    init_board(board);
    while (1) {
        print_board(board);
        next_generation(board);
        usleep(100000);
    }
    return 0;
}