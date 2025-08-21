//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5 // size of the board

// Define the structure of a card
typedef struct {
    char symbol;
    int value;
    int matched;
} Card;

void initBoard(Card board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j].symbol = 'X';
            board[i][j].value = -1;
            board[i][j].matched = 0;
        }
    }
}

void printBoard(Card board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j].symbol);
        }
        printf("\n");
    }
}

int checkMatch(Card board[SIZE][SIZE], int x, int y) {
    if (board[x][y].matched == 1) {
        return 0;
    }
    if (board[x][y].value == -1) {
        printf("You flipped over a card with an X. Try again.\n");
        return 0;
    }
    return 1;
}

void flipCard(Card board[SIZE][SIZE], int x, int y) {
    if (checkMatch(board, x, y) == 0) {
        return;
    }
    board[x][y].matched = 1;
}

int checkWin(Card board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j].matched == 0) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL)); // seed the random number generator
    Card board[SIZE][SIZE];
    initBoard(board);
    int moves = 0;
    while (1) {
        printBoard(board);
        int x, y;
        printf("Enter the row and column of the card you want to flip (0-4): ");
        scanf("%d%d", &x, &y);
        if (checkMatch(board, x, y) == 0) {
            moves++;
        } else if (checkWin(board) == 1) {
            printf("Congratulations! You won in %d moves.\n", moves);
            break;
        }
    }
    return 0;
}