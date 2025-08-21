//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int board[SIZE][SIZE];

void init_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j]) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void next_generation() {
    int i, j, count;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            count = 0;
            if (i > 0 && board[i-1][j]) count++;
            if (i < SIZE-1 && board[i+1][j]) count++;
            if (j > 0 && board[i][j-1]) count++;
            if (j < SIZE-1 && board[i][j+1]) count++;
            if (count == 3 || count == 2 && board[i][j]) {
                board[i][j] = 1;
            } else if (count < 2 || count == 3 &&!board[i][j]) {
                board[i][j] = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    int generation = 0;
    while (1) {
        system("clear");
        printf("Generation %d\n", generation);
        print_board();
        next_generation();
        generation++;
        usleep(100000);
    }
    return 0;
}