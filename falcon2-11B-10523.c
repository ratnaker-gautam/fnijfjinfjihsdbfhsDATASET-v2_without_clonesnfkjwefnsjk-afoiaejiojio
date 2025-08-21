//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define BOARD_SIZE 10
#define NEIGHBOURS 3

typedef struct {
    int alive;
    int position;
} Cell;

Cell cells[BOARD_SIZE * BOARD_SIZE];

void setup_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            cells[i * BOARD_SIZE + j].alive = 1;
            cells[i * BOARD_SIZE + j].position = i * BOARD_SIZE + j;
        }
    }
}

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (cells[i * BOARD_SIZE + j].alive) {
                printf("%d ", cells[i * BOARD_SIZE + j].position + 1);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void evolve() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            int neighbours = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((i + k) >= 0 && (i + k) < BOARD_SIZE && (j + l) >= 0 && (j + l) < BOARD_SIZE) {
                        neighbours += cells[(i + k) * BOARD_SIZE + (j + l)].alive;
                    }
                }
            }
            if (cells[i * BOARD_SIZE + j].alive && (neighbours == 2 || neighbours == 3)) {
                cells[i * BOARD_SIZE + j].alive = 1;
            } else if (!cells[i * BOARD_SIZE + j].alive && neighbours == 3) {
                cells[i * BOARD_SIZE + j].alive = 1;
            }
        }
    }
}

int main() {
    setup_board();
    for (int i = 0; i < 100; i++) {
        evolve();
        printf("Generation %d\n", i);
        print_board();
        printf("\n");
        sleep(1);
    }
    return 0;
}