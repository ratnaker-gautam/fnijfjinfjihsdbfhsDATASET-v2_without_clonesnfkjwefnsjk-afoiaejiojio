//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 60
#define POPULATION 200

int board[ROWS][COLS];

void init_board() {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    int i, j;

    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }

            int nx = x + i;
            int ny = y + j;

            if (nx >= 0 && nx < COLS && ny >= 0 && ny < ROWS) {
                count += board[ny][nx];
            }
        }
    }

    return count;
}

void next_generation() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(i, j);

            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

int main() {
    init_board();

    int generation = 0;

    while (1) {
        system("clear");
        print_board();
        printf("Generation: %d\n", generation);
        fflush(stdout);

        next_generation();
        generation++;

        usleep(100000);
    }

    return 0;
}