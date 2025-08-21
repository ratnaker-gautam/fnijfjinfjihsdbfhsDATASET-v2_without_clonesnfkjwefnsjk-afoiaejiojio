//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 80
#define POPULATION 50

enum {
    DEAD = 0,
    ALIVE = 1
};

void init(int board[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = DEAD;
        }
    }
}

void print_board(int board[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void next_generation(int board[HEIGHT][WIDTH]) {
    int i, j, neighbors;
    int new_board[HEIGHT][WIDTH];

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            neighbors = count_neighbors(board, i, j);
            if (board[i][j] == ALIVE && (neighbors < 2 || neighbors > 3)) {
                new_board[i][j] = DEAD;
            } else if (board[i][j] == DEAD && neighbors == 3) {
                new_board[i][j] = ALIVE;
            } else {
                new_board[i][j] = board[i][j];
            }
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int count_neighbors(int board[HEIGHT][WIDTH], int i, int j) {
    int count = 0;
    int x, y;

    for (x = -1; x <= 1; x++) {
        for (y = -1; y <= 1; y++) {
            if (x == 0 && y == 0)
                continue;

            int new_x = i + x;
            int new_y = j + y;

            if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH) {
                count += board[new_x][new_y];
            }
        }
    }

    return count;
}

int main() {
    int board[HEIGHT][WIDTH];
    int i, j;
    srand(time(NULL));

    init(board);

    for (i = 0; i < POPULATION; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        board[x][y] = ALIVE;
    }

    while (1) {
        print_board(board);
        next_generation(board);
        usleep(100000);
    }

    return 0;
}