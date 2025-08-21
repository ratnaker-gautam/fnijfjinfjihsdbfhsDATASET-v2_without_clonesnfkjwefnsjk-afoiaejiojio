//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: complex
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<stdbool.h>

#define ROWS 30
#define COLS 50

int board[ROWS][COLS];
int num_live_neighbours(int x, int y);
void next_generation(void);
void init_board(void);

int main() {
    srand(time(NULL));
    init_board();
    next_generation();
    return 0;
}

void init_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

int num_live_neighbours(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i == 0 && j == 0) || (i == -1 && j == -1) || (i == 1 && j == 1)) {
                continue;
            }
            if (board[(x + i + ROWS) % ROWS][(y + j + COLS) % COLS]) {
                count++;
            }
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int live_neighbours = num_live_neighbours(i, j);
            if (board[i][j] == 1 && (live_neighbours < 2 || live_neighbours > 3)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && live_neighbours == 3) {
                board[i][j] = 1;
            }
        }
    }
}