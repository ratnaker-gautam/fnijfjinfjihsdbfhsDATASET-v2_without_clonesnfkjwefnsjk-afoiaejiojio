//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 100
#define WINDOW_SIZE 10

int board[BOARD_SIZE][BOARD_SIZE];
int window[WINDOW_SIZE][WINDOW_SIZE];

void initialize() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void update() {
    int i, j;
    for (i = WINDOW_SIZE; i < BOARD_SIZE - WINDOW_SIZE; i++) {
        for (j = WINDOW_SIZE; j < BOARD_SIZE - WINDOW_SIZE; j++) {
            int count = 0;
            for (int k = -WINDOW_SIZE; k <= WINDOW_SIZE; k++) {
                for (int l = -WINDOW_SIZE; l <= WINDOW_SIZE; l++) {
                    count += board[(i + k) % BOARD_SIZE][(j + l) % BOARD_SIZE];
                }
            }
            if (board[i][j] == 1 && (count < 2 || count > 3)) {
                window[i - WINDOW_SIZE][j - WINDOW_SIZE] = 0;
            } else if (board[i][j] == 0 && count == 3) {
                window[i - WINDOW_SIZE][j - WINDOW_SIZE] = 1;
            }
        }
    }
    for (i = WINDOW_SIZE; i < BOARD_SIZE - WINDOW_SIZE; i++) {
        for (j = WINDOW_SIZE; j < BOARD_SIZE - WINDOW_SIZE; j++) {
            board[i][j] = window[i - WINDOW_SIZE][j - WINDOW_SIZE];
        }
    }
}

int main() {
    srand(time(NULL));
    initialize();
    while (1) {
        print_board();
        update();
    }
    return 0;
}