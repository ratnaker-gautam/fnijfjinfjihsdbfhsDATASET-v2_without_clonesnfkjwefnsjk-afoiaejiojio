//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

void generateCard(int card[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            card[i][j] = rand() % 15 + 1;
        }
    }
}

void printCard(int card[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

void markCard(int card[MAX_SIZE][MAX_SIZE], int num) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (card[i][j] == num) {
                card[i][j] = 0;
            }
        }
    }
}

int checkWin(int card[MAX_SIZE][MAX_SIZE]) {
    int i, j, k;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (card[i][j]!= 0) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int card[MAX_SIZE][MAX_SIZE];
    int num;
    int win = 0;
    int i, j;
    srand(time(0));
    generateCard(card);
    printCard(card);
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (card[i][j]!= 0) {
                printf("Enter a number: ");
                scanf("%d", &num);
                markCard(card, num);
                if (checkWin(card)) {
                    printf("Congratulations! You win!\n");
                    win = 1;
                    break;
                }
            }
        }
        if (win) {
            break;
        }
    }
    return 0;
}