//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 40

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
            printf("%c", board[i][j] + '0');
        }
        printf("\n");
    }
}

void next_generation() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int count = 0;
            if (i > 0 && board[i-1][j]) count++;
            if (i < SIZE - 1 && board[i+1][j]) count++;
            if (j > 0 && board[i][j-1]) count++;
            if (j < SIZE - 1 && board[i][j+1]) count++;

            if (board[i][j]) {
                if (count < 2) next_board[i][j] = 0;
                else if (count > 3) next_board[i][j] = 0;
                else next_board[i][j] = 1;
            } else {
                if (count == 3) next_board[i][j] = 1;
                else next_board[i][j] = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();

    int generation = 0;
    while (1) {
        print_board();
        printf("Generation %d\n", generation++);
        next_generation();
        system("clear");
        usleep(100000);
    }

    return 0;
}