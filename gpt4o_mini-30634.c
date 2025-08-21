//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define DIM 4
#define TOTAL_CARDS (DIM * DIM) / 2  // Total pairs
#define MAX_TRIES 10

char cardSymbols[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P'};
char board[DIM][DIM];
int revealed[DIM][DIM];
int pairsFound;

// Declaring functions
void initializeBoard();
void shuffleBoard();
void displayBoard();
void revealCard(int row, int col);
void hideCard(int row, int col);
int checkForMatch(int firstRow, int firstCol, int secondRow, int secondCol);
int isBoardFull();
void printInstructions();

int main() {
    srand(time(NULL));
    initializeBoard();
    printInstructions();

    int firstRow, firstCol, secondRow, secondCol;
    int tries = 0;

    while (pairsFound < TOTAL_CARDS && tries < MAX_TRIES) {
        displayBoard();
        printf("Enter the row and column to reveal the first card (0-3 0-3): ");
        scanf("%d %d", &firstRow, &firstCol);

        if (revealed[firstRow][firstCol]) {
            printf("Card already revealed! Choose another.\n");
            continue;
        }

        revealCard(firstRow, firstCol);
        displayBoard();

        printf("Enter the row and column to reveal the second card (0-3 0-3): ");
        scanf("%d %d", &secondRow, &secondCol);

        if (revealed[secondRow][secondCol]) {
            printf("Card already revealed! Choose another.\n");
            hideCard(firstRow, firstCol);
            continue;
        }

        revealCard(secondRow, secondCol);
        displayBoard();

        if (checkForMatch(firstRow, firstCol, secondRow, secondCol)) {
            printf("It's a match!\n");
            pairsFound++;
        } else {
            printf("Not a match! Try again.\n");
            sleep(2);  // Pause before hiding cards again
            hideCard(firstRow, firstCol);
            hideCard(secondRow, secondCol);
        }

        tries++;
        printf("Tries so far: %d\n", tries);
    }

    if (pairsFound == TOTAL_CARDS) {
        printf("Congratulations! You've found all pairs!\n");
    } else {
        printf("Game Over! Try again next time.\n");
    }

    return 0;
}

void initializeBoard() {
    memset(revealed, 0, sizeof(revealed));
    pairsFound = 0;
    shuffleBoard();
}

void shuffleBoard() {
    char temp[DIM * DIM];
    for (int i = 0; i < TOTAL_CARDS; i++) {
        temp[i * 2] = cardSymbols[i];
        temp[i * 2 + 1] = cardSymbols[i];
    }
    for (int i = TOTAL_CARDS * 2 - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char swap = temp[i];
        temp[i] = temp[j];
        temp[j] = swap;
    }
    for (int i = 0; i < DIM; i++) {
        for (int j = 0; j < DIM; j++) {
            board[i][j] = temp[i * DIM + j];
        }
    }
}

void displayBoard() {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < DIM; i++) {
        for (int j = 0; j < DIM; j++) {
            if (revealed[i][j]) {
                printf("%c ", board[i][j]);
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

void revealCard(int row, int col) {
    revealed[row][col] = 1;
}

void hideCard(int row, int col) {
    revealed[row][col] = 0;
}

int checkForMatch(int firstRow, int firstCol, int secondRow, int secondCol) {
    return board[firstRow][firstCol] == board[secondRow][secondCol];
}

int isBoardFull() {
    return pairsFound == TOTAL_CARDS;
}

void printInstructions() {
    printf("Welcome to the Memory Game!\n");
    printf("Match all pairs of cards to win.\n");
    printf("You have a maximum of %d tries.\n", MAX_TRIES);
    printf("Enter the row and column indices to reveal cards (0-3).\n");
}