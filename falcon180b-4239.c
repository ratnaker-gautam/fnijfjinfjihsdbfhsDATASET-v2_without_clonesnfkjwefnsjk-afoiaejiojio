//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5

void generateBingoCard(int card[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            card[i][j] = rand() % 15 + 1;
        }
    }
}

void printBingoCard(int card[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

int checkBingo(int card[MAX_ROWS][MAX_COLS]) {
    int i, j, k;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS - 4; j++) {
            for (k = 0; k < 5; k++) {
                if (card[i][j] == card[i][j + k]) {
                    return 0;
                }
            }
        }
    }
    for (i = 0; i < MAX_COLS; i++) {
        for (j = 0; j < MAX_ROWS - 4; j++) {
            for (k = 0; k < 5; k++) {
                if (card[j][i] == card[j + k][i]) {
                    return 0;
                }
            }
        }
    }
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (card[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int card[MAX_ROWS][MAX_COLS];
    generateBingoCard(card);
    printBingoCard(card);
    int i;
    for (i = 0; i < 5; i++) {
        int num = rand() % 15 + 1;
        if (checkBingo(card) == 1) {
            printf("Bingo! %d is the winning number.\n", num);
        } else {
            printf("Not a bingo.\n");
        }
    }
    return 0;
}