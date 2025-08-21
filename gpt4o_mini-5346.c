//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_ROWS 5
#define BINGO_COLS 5
#define MAX_NUMBER 75

typedef struct {
    int board[BINGO_ROWS][BINGO_COLS];
    bool marked[BINGO_ROWS][BINGO_COLS];
} BingoCard;

void initializeCard(BingoCard *card);
void printCard(const BingoCard *card);
void markNumber(BingoCard *card, int number);
bool checkWin(const BingoCard *card);
void generateNumber(int *number);
bool isNumberCalled(int calledNumbers[], int size, int number);

int main() {
    BingoCard playerCard;
    int calledNumbers[MAX_NUMBER] = {0};
    int numberOfCalled = 0;
    bool gameWon = false;

    srand(time(NULL));
    initializeCard(&playerCard);

    while (!gameWon) {
        int number;
        generateNumber(&number);
        
        if (!isNumberCalled(calledNumbers, numberOfCalled, number)) {
            calledNumbers[numberOfCalled++] = number;
            markNumber(&playerCard, number);
            printf("Number called: %d\n", number);
            printCard(&playerCard);
            gameWon = checkWin(&playerCard);
        } else {
            printf("Number %d was already called. Generating a new number.\n", number);
        }

        // Sleep to simulate a delay for called number
        sleep(1);
    }

    printf("Congratulations! You've won!\n");
    return 0;
}

void initializeCard(BingoCard *card) {
    for (int i = 0; i < BINGO_ROWS; i++) {
        for (int j = 0; j < BINGO_COLS; j++) {
            card->marked[i][j] = false;
            card->board[i][j] = (i * 15) + (j + 1) + (rand() % 15); // unique number generation logic
        }
    }
    card->board[2][2] = 0; // Free space in the center for BINGO
    card->marked[2][2] = true;
}

void printCard(const BingoCard *card) {
    printf("B  I  N  G  O\n");
    for (int i = 0; i < BINGO_ROWS; i++) {
        for (int j = 0; j < BINGO_COLS; j++) {
            if (card->marked[i][j]) {
                printf(" * ");
            } else {
                printf("%2d ", card->board[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void markNumber(BingoCard *card, int number) {
    for (int i = 0; i < BINGO_ROWS; i++) {
        for (int j = 0; j < BINGO_COLS; j++) {
            if (card->board[i][j] == number) {
                card->marked[i][j] = true;
            }
        }
    }
}

bool checkWin(const BingoCard *card) {
    // Check rows and columns for a win
    for (int i = 0; i < BINGO_ROWS; i++) {
        bool winRow = true;
        bool winCol = true;
        for (int j = 0; j < BINGO_COLS; j++) {
            if (!card->marked[i][j]) {
                winRow = false;
            }
            if (!card->marked[j][i]) {
                winCol = false;
            }
        }
        if (winRow || winCol) {
            return true;
        }
    }

    // Check diagonals
    bool winDiagonal1 = true, winDiagonal2 = true;
    for (int i = 0; i < BINGO_ROWS; i++) {
        if (!card->marked[i][i]) {
            winDiagonal1 = false;
        }
        if (!card->marked[i][BINGO_ROWS - 1 - i]) {
            winDiagonal2 = false;
        }
    }
    
    return winDiagonal1 || winDiagonal2;
}

void generateNumber(int *number) {
    *number = rand() % MAX_NUMBER + 1;
}

bool isNumberCalled(int calledNumbers[], int size, int number) {
    for (int i = 0; i < size; i++) {
        if (calledNumbers[i] == number) {
            return true;
        }
    }
    return false;
}