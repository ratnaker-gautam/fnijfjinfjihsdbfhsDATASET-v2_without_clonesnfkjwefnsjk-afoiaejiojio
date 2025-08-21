//Falcon-180B DATASET v1.0 Category: Table Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void printTable(int table[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", table[i][j]);
        }
        printf("\n");
    }
}

void generateTable(int table[SIZE][SIZE]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            table[i][j] = rand() % 10;
        }
    }
}

void playGame(int table[SIZE][SIZE], int player) {
    int i, j, sum = 0;
    printf("Player %d's turn:\n", player);
    printTable(table);
    while (1) {
        printf("Enter row and column: ");
        scanf("%d %d", &i, &j);
        if (table[i][j] == 0) {
            table[i][j] = player;
            sum += table[i][j];
            break;
        }
    }
    if (sum == 15) {
        printf("Player %d wins!\n", player);
        exit(0);
    }
    playGame(table, player == 1? 2 : 1);
}

int main() {
    int table[SIZE][SIZE];
    generateTable(table);
    playGame(table, 1);
    return 0;
}