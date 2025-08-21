//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define ALIVE 1
#define DEAD 0

int board[ROWS][COLS];
int next_board[ROWS][COLS];

void init_board() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = (rand() % 2)? ALIVE : DEAD;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]? '#' : '.');
        }
        printf("\n");
    }
}

void apply_rules() {
    int i, j, k, count;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count = 0;
            for (k = -1; k <= 1; k++) {
                count += board[(i + k + ROWS) % ROWS][(j + k + COLS) % COLS];
            }
            if (board[i][j] == ALIVE) {
                next_board[i][j] = (count == 2 || count == 3)? ALIVE : DEAD;
            } else {
                next_board[i][j] = (count == 3)? ALIVE : DEAD;
            }
        }
    }
}

void swap_boards() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = next_board[i][j];
        }
    }
}

int main() {
    init_board();
    while (1) {
        print_board();
        apply_rules();
        swap_boards();
        usleep(100000);
    }
    return 0;
}