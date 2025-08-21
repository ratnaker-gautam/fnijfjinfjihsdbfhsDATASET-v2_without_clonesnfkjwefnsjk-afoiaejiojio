//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
#define CELL_SIZE 10

void init_board(int board[][HEIGHT]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void draw_board(int board[][HEIGHT]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void next_generation(int board[][HEIGHT]) {
    int new_board[HEIGHT][WIDTH];
    int i, j, k, count;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            count = 0;
            for (k = -1; k <= 1; k++) {
                if (i + k >= 0 && i + k < HEIGHT && j + k >= 0 && j + k < WIDTH) {
                    count += board[i + k][j + k];
                }
            }
            if (board[i][j] == 1 && (count < 2 || count > 3)) {
                new_board[i][j] = 0;
            } else if (board[i][j] == 1 && count == 2 || count == 3) {
                new_board[i][j] = 1;
            } else if (board[i][j] == 0 && count == 3) {
                new_board[i][j] = 1;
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

int main() {
    srand(time(NULL));
    int board[HEIGHT][WIDTH];
    init_board(board);

    while (1) {
        draw_board(board);
        next_generation(board);
        usleep(100000);
    }

    return 0;
}