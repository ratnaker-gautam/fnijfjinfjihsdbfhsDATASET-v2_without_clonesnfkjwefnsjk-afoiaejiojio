//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10

void initBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = -1;
        }
    }
}

void printBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %d ", board[i][j]);
        }
        printf("\n");
    }
}

void placeCard(int board[SIZE][SIZE], int card) {
    int x, y;
    do {
        x = rand() % SIZE;
        y = rand() % SIZE;
    } while (board[x][y]!= -1);
    board[x][y] = card;
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    initBoard(board);
    int deck[52];
    for (int i = 0; i < 52; i++) {
        deck[i] = i + 1;
    }
    for (int i = 0; i < 26; i++) {
        placeCard(board, deck[i]);
    }
    printBoard(board);
    int choice;
    int matches = 0;
    while (matches < 13) {
        printf("Enter your choice: ");
        scanf("%d", &choice);
        if (board[choice / SIZE][choice % SIZE]!= -1) {
            int card = board[choice / SIZE][choice % SIZE];
            if (card == deck[matches * 2] || card == deck[matches * 2 + 1]) {
                matches++;
            } else {
                printf("Mismatch\n");
                board[choice / SIZE][choice % SIZE] = -1;
                board[deck[matches * 2] / SIZE][deck[matches * 2] % SIZE] = -1;
                board[deck[matches * 2 + 1] / SIZE][deck[matches * 2 + 1] % SIZE] = -1;
                matches = 0;
            }
        } else {
            printf("Invalid choice\n");
        }
    }
    printf("You win!\n");
    return 0;
}