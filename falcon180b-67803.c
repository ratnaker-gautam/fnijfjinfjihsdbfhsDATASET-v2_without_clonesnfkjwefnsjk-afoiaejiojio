//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define POPULATION 150

void init_board(char board[HEIGHT][WIDTH]) {
    int i, j;
    srand(time(NULL));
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
            printf("%c", board[i][j] + '0');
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
            if (i > 0 && board[i - 1][j] == 1) count++;
            if (i < HEIGHT - 1 && board[i + 1][j] == 1) count++;
            if (j > 0 && board[i][j - 1] == 1) count++;
            if (j < WIDTH - 1 && board[i][j + 1] == 1) count++;

            if (board[i][j] == 1 && (count < 2 || count > 3)) {
                new_board[i][j] = 0;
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
    char board[HEIGHT][WIDTH];
    int generation = 0;

    init_board(board);

    while (1) {
        system("clear");
        printf("Generation %d\n", generation);
        print_board(board);
        next_generation(board);
        generation++;
        usleep(100000);
    }

    return 0;
}