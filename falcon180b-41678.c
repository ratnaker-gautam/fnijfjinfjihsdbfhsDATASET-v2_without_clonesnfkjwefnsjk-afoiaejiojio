//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define NEIGHBORS 8

enum {
    DEAD = 0,
    ALIVE = 1
};

int board[ROWS][COLS];

void init_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = DEAD;
        }
    }
}

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void count_neighbors(int x, int y, int count[NEIGHBORS]) {
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = (i + x) % ROWS;
            int ny = (j + y) % COLS;
            if (nx >= 0 && ny >= 0 && nx < ROWS && ny < COLS) {
                count[(i + 1) * 3 + j + 1] = board[nx][ny];
            }
        }
    }
}

void update_board() {
    for (int i = 1; i < ROWS - 1; i++) {
        for (int j = 1; j < COLS - 1; j++) {
            int count = 0;
            count_neighbors(i, j, count);
            if (board[i][j] == ALIVE && (count < 2 || count > 3)) {
                board[i][j] = DEAD;
            } else if (board[i][j] == DEAD && count == 3) {
                board[i][j] = ALIVE;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    init_board();

    for (int i = 0; i < 10; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        board[x][y] = ALIVE;
    }

    while (1) {
        print_board();
        update_board();
        usleep(100000);
    }

    return 0;
}