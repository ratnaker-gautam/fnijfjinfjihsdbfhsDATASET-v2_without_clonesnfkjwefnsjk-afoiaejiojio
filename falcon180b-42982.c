//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 50

int board[ROWS][COLS];
int next_board[ROWS][COLS];

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && board[(y + i + ROWS) % ROWS][(x + j + COLS) % COLS] == 1) {
                count++;
            }
        }
    }
    return count;
}

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }

    while (1) {
        print_board();
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                int neighbors = count_neighbors(i, j);
                if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                    next_board[i][j] = 0;
                } else if (board[i][j] == 0 && neighbors == 3) {
                    next_board[i][j] = 1;
                } else {
                    next_board[i][j] = board[i][j];
                }
            }
        }

        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                board[i][j] = next_board[i][j];
            }
        }
    }

    return 0;
}