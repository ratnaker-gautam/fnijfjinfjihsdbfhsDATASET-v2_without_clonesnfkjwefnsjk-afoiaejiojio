//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define TRUE 1
#define FALSE 0

typedef struct cell {
    int x;
    int y;
    int is_alive;
} Cell;

int random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void print_board(Cell board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j].is_alive) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void init_board(Cell board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j].is_alive = FALSE;
        }
    }
}

void game_of_life(Cell board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) {
                        continue;
                    }
                    int x = i + k;
                    int y = j + l;
                    if (x >= 0 && x < SIZE && y >= 0 && y < SIZE) {
                        if (board[x][y].is_alive) {
                            neighbors++;
                        }
                    }
                }
            }
            if (neighbors == 3 &&!board[i][j].is_alive) {
                board[i][j].is_alive = TRUE;
            } else if (neighbors!= 2 && neighbors!= 3) {
                board[i][j].is_alive = FALSE;
            }
        }
    }
}

int main() {
    Cell board[SIZE][SIZE];
    init_board(board);
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j].is_alive = random_number(0, 1);
        }
    }
    print_board(board);
    game_of_life(board);
    print_board(board);
    return 0;
}