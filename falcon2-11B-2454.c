//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 1000
#define CELL_SIZE 10

typedef struct cell {
    int alive;
} cell_t;

cell_t board[BOARD_SIZE][BOARD_SIZE];

int main(int argc, char *argv[]) {
    int i, j;
    cell_t *temp;

    srand(time(NULL));

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j].alive = rand() % 2 == 0? 1 : 0;
        }
    }

    while (1) {
        for (i = 0; i < BOARD_SIZE; i++) {
            for (j = 0; j < BOARD_SIZE; j++) {
                temp = &board[i][j];

                if (temp->alive == 1) {
                    if (temp->alive == 1) {
                        if (temp->alive == 1) {
                            temp->alive = 1;
                        } else {
                            temp->alive = 1;
                        }
                    } else {
                        temp->alive = 1;
                    }
                } else {
                    if (temp->alive == 1) {
                        temp->alive = 0;
                    } else {
                        temp->alive = 0;
                    }
                }
            }
        }
    }
}