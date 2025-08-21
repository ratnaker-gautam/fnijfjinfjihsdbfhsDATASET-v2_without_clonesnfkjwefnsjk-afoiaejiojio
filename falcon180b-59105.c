//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: puzzling
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define SIZE 50

void init(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 0)
                printf(" ");
            else
                printf("#");
        }
        printf("\n");
    }
}

void next(int board[SIZE][SIZE]) {
    int new_board[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int count = 0;
            if (i > 0 && board[i - 1][j] == 1)
                count++;
            if (i < SIZE - 1 && board[i + 1][j] == 1)
                count++;
            if (j > 0 && board[i][j - 1] == 1)
                count++;
            if (j < SIZE - 1 && board[i][j + 1] == 1)
                count++;
            if (count == 3 || count == 4)
                new_board[i][j] = 1;
            else
                new_board[i][j] = 0;
        }
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    init(board);
    printf("Initial state:\n");
    print(board);
    while (1) {
        system("clear");
        next(board);
        printf("Next state:\n");
        print(board);
        printf("\nPress enter to continue...");
        fflush(stdin);
        getchar();
    }
    return 0;
}