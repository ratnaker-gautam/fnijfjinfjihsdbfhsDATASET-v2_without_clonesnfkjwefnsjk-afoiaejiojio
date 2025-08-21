//Falcon-180B DATASET v1.0 Category: Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define MAX_NUM 100

void generateBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % MAX_NUM;
        }
    }
}

void printBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void shuffleBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int k = rand() % SIZE;
            int l = rand() % SIZE;
            int m = rand() % SIZE;
            int n = rand() % SIZE;
            swap(&board[i][j], &board[k][l]);
            swap(&board[i][j], &board[m][n]);
        }
    }
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    generateBoard(board);
    printBoard(board);
    shuffleBoard(board);
    printBoard(board);
    return 0;
}