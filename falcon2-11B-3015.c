//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define BOARD_SIZE 100

void print_board(int board[][BOARD_SIZE]);
void initialize_board(int board[][BOARD_SIZE]);
void update_board(int board[][BOARD_SIZE], int x, int y, int value);

int main() {
    int board[BOARD_SIZE][BOARD_SIZE];
    initialize_board(board);
    printf("Initial Board:\n");
    print_board(board);
    srand(time(NULL));
    int generations = 0;
    while (generations < 100) {
        generations++;
        printf("Generations: %d\n", generations);
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                int neighbors = 0;
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (k == 0 && l == 0) continue;
                        int x = i + k;
                        int y = j + l;
                        if (x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE) {
                            neighbors++;
                        }
                    }
                }
                if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                    update_board(board, i, j, 0);
                } else if (board[i][j] == 0 && neighbors == 3) {
                    update_board(board, i, j, 1);
                }
            }
        }
        printf("New Board:\n");
        print_board(board);
    }
    return 0;
}

void print_board(int board[][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%3d ", board[i][j]);
        }
        printf("\n");
    }
}

void initialize_board(int board[][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = rand() % 2 == 0;
        }
    }
}

void update_board(int board[][BOARD_SIZE], int x, int y, int value) {
    board[x][y] = value;
}