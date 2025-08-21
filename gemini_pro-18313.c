//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define NUM_CALLS 75

typedef struct {
    int number;
    bool marked;
} BingoCell;

typedef struct {
    BingoCell cells[ROWS][COLS];
    bool hasWon;
} BingoCard;

void generateRandomCard(BingoCard *card) {
    int numbers[NUM_CALLS];
    for (int i = 0; i < NUM_CALLS; i++) {
        numbers[i] = i + 1;
    }

    for (int i = 0; i < NUM_CALLS; i++) {
        int j = rand() % (NUM_CALLS - i);
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            card->cells[i][j].number = numbers[count++];
            card->cells[i][j].marked = false;
        }
    }
}

void displayCard(BingoCard *card) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%2d ", card->cells[i][j].number);
        }
        printf("\n");
    }
}

bool checkRow(BingoCard *card, int row) {
    for (int i = 0; i < COLS; i++) {
        if (!card->cells[row][i].marked) {
            return false;
        }
    }
    return true;
}

bool checkCol(BingoCard *card, int col) {
    for (int i = 0; i < ROWS; i++) {
        if (!card->cells[i][col].marked) {
            return false;
        }
    }
    return true;
}

bool checkDiag1(BingoCard *card) {
    for (int i = 0; i < ROWS; i++) {
        if (!card->cells[i][i].marked) {
            return false;
        }
    }
    return true;
}

bool checkDiag2(BingoCard *card) {
    for (int i = 0; i < ROWS; i++) {
        if (!card->cells[i][ROWS - 1 - i].marked) {
            return false;
        }
    }
    return true;
}

bool checkWin(BingoCard *card) {
    for (int i = 0; i < ROWS; i++) {
        if (checkRow(card, i)) {
            return true;
        }
    }

    for (int i = 0; i < COLS; i++) {
        if (checkCol(card, i)) {
            return true;
        }
    }

    if (checkDiag1(card)) {
        return true;
    }

    if (checkDiag2(card)) {
        return true;
    }

    return false;
}

int main() {
    srand(time(NULL));

    BingoCard card;
    generateRandomCard(&card);

    int calls[NUM_CALLS];
    for (int i = 0; i < NUM_CALLS; i++) {
        calls[i] = rand() % NUM_CALLS + 1;
    }

    printf("Bingo Card:\n");
    displayCard(&card);

    printf("\nBingo Calls:\n");
    for (int i = 0; i < NUM_CALLS; i++) {
        printf("%2d ", calls[i]);
    }

    printf("\n\n");

    int callIndex = 0;
    while (!checkWin(&card) && callIndex < NUM_CALLS) {
        int call = calls[callIndex++];

        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (card.cells[i][j].number == call) {
                    card.cells[i][j].marked = true;
                }
            }
        }

        displayCard(&card);

        printf("\n");
    }

    if (checkWin(&card)) {
        printf("You won! Congratulations!\n");
    } else {
        printf("You lost. Better luck next time!\n");
    }

    return 0;
}