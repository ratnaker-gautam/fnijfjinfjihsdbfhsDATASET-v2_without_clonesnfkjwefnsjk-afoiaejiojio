//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

typedef struct {
    int number;
    int marked;
} BingoCell;

typedef struct {
    BingoCell board[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initializeBingoCard(BingoCard *card);
void printBingoCard(const BingoCard *card);
int drawNumber(int *drawnNumbers, int *count);
int checkBingo(const BingoCard *card);
void markNumber(BingoCard *card, int number);

int main() {
    BingoCard playerCard;
    int drawnNumbers[MAX_NUMBER] = {0};
    int drawCount = 0;

    printf("Welcome to the Bingo Game!\n");

    initializeBingoCard(&playerCard);
    printBingoCard(&playerCard);

    while (1) {
        int drawnNumber = drawNumber(drawnNumbers, &drawCount);
        if (drawnNumber == -1) {
            printf("All numbers have been drawn!\n");
            break;
        }

        printf("Number drawn: %d\n", drawnNumber);
        markNumber(&playerCard, drawnNumber);
        printBingoCard(&playerCard);
        
        if (checkBingo(&playerCard)) {
            printf("Bingo! You've won!\n");
            break;
        }
    }

    return 0;
}

void initializeBingoCard(BingoCard *card) {
    int numbers[MAX_NUMBER] = {0};

    srand(time(NULL));
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            int newNumber;
            int isUnique;

            do {
                isUnique = 1;
                newNumber = rand() % MAX_NUMBER + 1;

                // Ensure unique numbers in the card
                for (int k = 0; k < i * BINGO_SIZE + j; k++) {
                    if (numbers[k] == newNumber) {
                        isUnique = 0;
                        break;
                    }
                }
            } while (!isUnique);

            card->board[i][j].number = newNumber;
            card->board[i][j].marked = 0; 
            numbers[i * BINGO_SIZE + j] = newNumber;
        }
    }

    // Set the center value to be marked (free space in Bingo)
    card->board[BINGO_SIZE / 2][BINGO_SIZE / 2].marked = 1;
}

void printBingoCard(const BingoCard *card) {
    printf("\nBingo Card:\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->board[i][j].marked) {
                printf("%2d* ", card->board[i][j].number);
            } else {
                printf("%2d  ", card->board[i][j].number);
            }
        }
        printf("\n");
    }
    printf("\n");
}

int drawNumber(int *drawnNumbers, int *count) {
    if (*count >= MAX_NUMBER) {
        return -1; // No more numbers to draw
    }

    int number;
    while (1) {
        number = rand() % MAX_NUMBER + 1;

        // Check if number is already drawn
        int isAlreadyDrawn = 0;
        for (int i = 0; i < *count; i++) {
            if (drawnNumbers[i] == number) {
                isAlreadyDrawn = 1;
                break;
            }
        }

        if (!isAlreadyDrawn) {
            drawnNumbers[*count] = number;
            (*count)++;
            return number;
        }
    }
}

void markNumber(BingoCard *card, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->board[i][j].number == number) {
                card->board[i][j].marked = 1;
                return;
            }
        }
    }
}

int checkBingo(const BingoCard *card) {
    // Check rows
    for (int i = 0; i < BINGO_SIZE; i++) {
        int rowMarked = 1;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (!card->board[i][j].marked) {
                rowMarked = 0;
                break;
            }
        }
        if (rowMarked) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BINGO_SIZE; j++) {
        int columnMarked = 1;
        for (int i = 0; i < BINGO_SIZE; i++) {
            if (!card->board[i][j].marked) {
                columnMarked = 0;
                break;
            }
        }
        if (columnMarked) {
            return 1;
        }
    }

    // Check diagonals
    int diagonal1Marked = 1, diagonal2Marked = 1;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (!card->board[i][i].marked) {
            diagonal1Marked = 0;
        }
        if (!card->board[i][BINGO_SIZE - i - 1].marked) {
            diagonal2Marked = 0;
        }
    }

    return diagonal1Marked || diagonal2Marked;
}