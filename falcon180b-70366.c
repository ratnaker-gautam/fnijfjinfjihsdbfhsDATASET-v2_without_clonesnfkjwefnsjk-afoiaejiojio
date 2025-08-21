//Falcon-180B DATASET v1.0 Category: Table Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void createTable(int table[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            table[i][j] = 0;
        }
    }
}

void printTable(int table[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", table[i][j]);
        }
        printf("\n");
    }
}

void playGame(int table[SIZE][SIZE], int player) {
    int i, j;
    int row, col;
    int count = 0;
    while (count < SIZE * SIZE) {
        srand(time(NULL));
        row = rand() % SIZE;
        col = rand() % SIZE;
        if (table[row][col] == 0) {
            table[row][col] = player;
            count++;
        }
    }
}

int winner(int table[SIZE][SIZE]) {
    int i, j;
    int count = 0;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (table[i][j] == 1) {
                count++;
            }
        }
    }
    if (count >= SIZE * SIZE - 1) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    int table[SIZE][SIZE];
    int player = 1;
    int i, j;
    createTable(table);
    playGame(table, player);
    printTable(table);
    while (!winner(table)) {
        printf("Player %d's turn\n", player);
        printf("Enter row and column: ");
        scanf("%d %d", &i, &j);
        if (table[i-1][j-1] == 0) {
            table[i-1][j-1] = player;
            if (winner(table)) {
                printf("Player %d wins!\n", player);
            }
        } else {
            printf("Invalid move!\n");
        }
        player ^= 1;
    }
    return 0;
}