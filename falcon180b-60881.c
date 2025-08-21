//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define ALIVE 1
#define DEAD 0

int board[ROWS][COLS];
int num_live_cells = 0;

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_live_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = (x + i + ROWS) % ROWS;
            int ny = (y + j + COLS) % COLS;
            if ((i!= 0 || j!= 0) && board[nx][ny] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void update_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int live_neighbors = count_live_neighbors(i, j);
            if (board[i][j] == ALIVE && (live_neighbors < 2 || live_neighbors > 3)) {
                board[i][j] = DEAD;
            } else if (board[i][j] == DEAD && live_neighbors == 3) {
                board[i][j] = ALIVE;
            }
        }
    }
    num_live_cells = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == ALIVE) {
                num_live_cells++;
            }
        }
    }
}

int main() {
    init_board();
    while (1) {
        print_board();
        update_board();
        if (num_live_cells == 0) {
            break;
        }
    }
    return 0;
}