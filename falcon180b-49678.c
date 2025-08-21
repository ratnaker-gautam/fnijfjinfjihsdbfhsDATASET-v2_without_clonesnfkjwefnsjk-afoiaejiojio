//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define POPULATION_DENSITY 0.5

void init_board(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation(int board[HEIGHT][WIDTH]) {
    int new_board[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            int alive_neighbours = 0;

            if (i > 0 && board[i-1][j]) {
                ++alive_neighbours;
            }

            if (i < HEIGHT - 1 && board[i+1][j]) {
                ++alive_neighbours;
            }

            if (j > 0 && board[i][j-1]) {
                ++alive_neighbours;
            }

            if (j < WIDTH - 1 && board[i][j+1]) {
                ++alive_neighbours;
            }

            if (alive_neighbours == 3 || alive_neighbours == 2 && board[i][j]) {
                new_board[i][j] = 1;
            } else {
                new_board[i][j] = 0;
            }
        }
    }

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    srand(time(NULL));

    int board[HEIGHT][WIDTH];
    init_board(board);

    while (1) {
        print_board(board);
        next_generation(board);

        if (getchar() == 'q') {
            break;
        }
    }

    return 0;
}