//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define ALIVE 1
#define DEAD 0

int board[ROWS][COLS];
int next_board[ROWS][COLS];
int count_live_neighbors(int x, int y);
void print_board(int board[ROWS][COLS]);
void next_generation(int board[ROWS][COLS], int next_board[ROWS][COLS]);

int main() {
    srand(time(0));
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }

    while (1) {
        print_board(board);
        next_generation(board, next_board);
        printf("Press enter to continue...\n");
        getchar();
        memcpy(board, next_board, sizeof(next_board));
    }

    return 0;
}

int count_live_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && board[(x + i + ROWS) % ROWS][(y + j + COLS) % COLS] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void print_board(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation(int board[ROWS][COLS], int next_board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int live_neighbors = count_live_neighbors(i, j);
            if (board[i][j] == ALIVE) {
                next_board[i][j] = (live_neighbors == 2 || live_neighbors == 3)? ALIVE : DEAD;
            } else {
                next_board[i][j] = (live_neighbors == 3)? ALIVE : DEAD;
            }
        }
    }
}