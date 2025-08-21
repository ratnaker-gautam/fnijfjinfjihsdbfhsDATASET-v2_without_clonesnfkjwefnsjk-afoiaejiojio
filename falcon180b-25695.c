//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printBingoCard(int card[5][5]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

int checkRow(int card[5][5], int row) {
    for (int i = 0; i < 5; i++) {
        if (card[row][i]!= i + 1) {
            return 0;
        }
    }
    return 1;
}

int checkCol(int card[5][5], int col) {
    for (int i = 0; i < 5; i++) {
        if (card[i][col]!= i + 1) {
            return 0;
        }
    }
    return 1;
}

int checkDiag(int card[5][5]) {
    return (checkRow(card, 0) && checkCol(card, 4)) || (checkRow(card, 4) && checkCol(card, 0));
}

void generateCard(int card[5][5]) {
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            card[i][j] = rand() % 15 + 1;
        }
    }
}

int main() {
    int card[5][5];
    generateCard(card);
    printBingoCard(card);
    return 0;
}