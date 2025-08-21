//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 80
#define POPULATION_DENSITY 0.5

void init(char board[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(char board[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]? '#' : '.');
        }
        printf("\n");
    }
}

void next_generation(char board[HEIGHT][WIDTH]) {
    int i, j, count;
    char new_board[HEIGHT][WIDTH];

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            count = 0;
            if (i > 0 && board[i - 1][j]) count++;
            if (i < HEIGHT - 1 && board[i + 1][j]) count++;
            if (j > 0 && board[i][j - 1]) count++;
            if (j < WIDTH - 1 && board[i][j + 1]) count++;

            if (board[i][j]) {
                if (count < 2 || count > 3) new_board[i][j] = 0;
                else new_board[i][j] = 1;
            } else {
                if (count == 3) new_board[i][j] = 1;
                else new_board[i][j] = 0;
            }
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main(void) {
    char board[HEIGHT][WIDTH];
    int i;

    srand(time(NULL));
    init(board);

    while (1) {
        print_board(board);
        next_generation(board);
        for (i = 0; i < 1000000; i++) {
            asm("nop");
        }
    }

    return 0;
}