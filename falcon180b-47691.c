//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 25
#define COLS 80
#define ALIVE 1
#define DEAD 0

int board[ROWS][COLS];

void init() {
    srand(time(NULL));
    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            if(board[i][j] == ALIVE) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void next_generation() {
    int new_board[ROWS][COLS];

    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            int alive_neighbours = 0;

            if(i > 0 && board[i - 1][j] == ALIVE) {
                alive_neighbours++;
            }

            if(i < ROWS - 1 && board[i + 1][j] == ALIVE) {
                alive_neighbours++;
            }

            if(j > 0 && board[i][j - 1] == ALIVE) {
                alive_neighbours++;
            }

            if(j < COLS - 1 && board[i][j + 1] == ALIVE) {
                alive_neighbours++;
            }

            if(alive_neighbours == 3 || alive_neighbours == 4) {
                new_board[i][j] = ALIVE;
            } else if(alive_neighbours == 2) {
                new_board[i][j] = board[i][j];
            } else {
                new_board[i][j] = DEAD;
            }
        }
    }

    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    init();

    int generation = 0;

    while(1) {
        print_board();
        next_generation();
        generation++;

        if(generation == 100) {
            break;
        }
    }

    return 0;
}