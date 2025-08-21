//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5

typedef struct {
    int number;
    int marked;
} BingoCell;

typedef struct {
    BingoCell board[BINGO_SIZE][BINGO_SIZE];
    int markedCount;
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    int numbers[BINGO_SIZE * BINGO_SIZE];
    for (int i = 0; i < BINGO_SIZE * BINGO_SIZE; i++) {
        numbers[i] = i + 1;
    }

    // Shuffle the numbers
    for (int i = 0; i < BINGO_SIZE * BINGO_SIZE; i++) {
        int j = rand() % (BINGO_SIZE * BINGO_SIZE);
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    // Populate the Bingo Card
    int k = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            card->board[i][j].number = numbers[k++];
            card->board[i][j].marked = 0;
        }
    }
    card->markedCount = 0;

    // Set the free space in the middle
    card->board[BINGO_SIZE / 2][BINGO_SIZE / 2].marked = 1;
    card->markedCount++;
}

void printBingoCard(BingoCard *card) {
    printf("----------Bingo Card----------\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->board[i][j].marked) {
                printf("[X] ");
            } else {
                printf("[%d] ", card->board[i][j].number);
            }
        }
        printf("\n");
    }
    printf("------------------------------\n");
}

void markNumber(BingoCard *card, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->board[i][j].number == number) {
                if (!card->board[i][j].marked) {
                    card->board[i][j].marked = 1;
                    card->markedCount++;
                }
            }
        }
    }
}

int checkForBingo(BingoCard *card) {
    // Check rows and columns for Bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        int rowMarked = 1;
        int colMarked = 1;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (!card->board[i][j].marked) rowMarked = 0;
            if (!card->board[j][i].marked) colMarked = 0;
        }
        if (rowMarked || colMarked) return 1;
    }

    // Check diagonals
    int diag1Marked = 1;
    int diag2Marked = 1;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (!card->board[i][i].marked) diag1Marked = 0;
        if (!card->board[i][BINGO_SIZE - 1 - i].marked) diag2Marked = 0;
    }
    return diag1Marked || diag2Marked;
}

int main() {
    srand(time(NULL));

    BingoCard playerCard;
    initializeBingoCard(&playerCard);
    printBingoCard(&playerCard);

    int calledNumber;
    printf("Bingo Call Simulation! Type -1 to stop.\n");
    while (1) {
        printf("Enter called number: ");
        scanf("%d", &calledNumber);
        if (calledNumber == -1) {
            printf("Bingo call simulation ended.\n");
            break;
        }

        markNumber(&playerCard, calledNumber);
        printBingoCard(&playerCard);
        
        if (checkForBingo(&playerCard)) {
            printf("Bingo! You've won!\n");
            break;
        }
    }

    return 0;
}