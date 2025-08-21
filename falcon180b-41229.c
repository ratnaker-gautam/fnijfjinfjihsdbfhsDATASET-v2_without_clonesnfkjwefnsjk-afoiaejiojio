//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

int board[SIZE][SIZE];
int next_board[SIZE][SIZE];

void init_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j]) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void next_generation() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int count = 0;
            if (board[i][j]) {
                if (board[(i-1)%SIZE][j]) count++;
                if (board[(i+1)%SIZE][j]) count++;
                if (board[i][(j-1)%SIZE]) count++;
                if (board[i][(j+1)%SIZE]) count++;
            }
            next_board[i][j] = (count == 3) || (count == 2 && board[i][j]);
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();

    while (1) {
        print_board();
        next_generation();
        printf("Press enter to continue\n");
        getchar();
    }

    return 0;
}