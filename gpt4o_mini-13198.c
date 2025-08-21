//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

// Structure to represent a Bingo card
typedef struct {
    int grid[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

// Function to initialize a Bingo card with random numbers
void initializeCard(BingoCard *card) {
    int numbers[MAX_NUMBER + 1] = {0};
    int num;
    srand(time(0));

    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            do {
                num = rand() % MAX_NUMBER + 1;
            } while (numbers[num] == 1);
            numbers[num] = 1;
            card->grid[i][j] = num;
            card->marked[i][j] = 0;
        }
    }
    card->marked[BINGO_SIZE / 2][BINGO_SIZE / 2] = 1; // Free space in the center
}

// Function to print the Bingo card
void printCard(BingoCard *card) {
    printf("B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->marked[i][j]) {
                printf("[*] ");
            } else {
                printf("[%2d] ", card->grid[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Function to mark a called number on the Bingo card
void markNumber(BingoCard *card, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->grid[i][j] == number) {
                card->marked[i][j] = 1;
            }
        }
    }
}

// Function to check for Bingo
int checkBingo(BingoCard *card) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        int row = 1, col = 1;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (!card->marked[i][j]) row = 0;
            if (!card->marked[j][i]) col = 0;
        }
        if (row || col) return 1;
    }

    // Check diagonals
    int diag1 = 1, diag2 = 1;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (!card->marked[i][i]) diag1 = 0;
        if (!card->marked[i][BINGO_SIZE - i - 1]) diag2 = 0;
    }
    return diag1 || diag2;
}

// Function to simulate calling numbers
void callNumbers(BingoCard *card) {
    int calledCount = 0;
    int calledNumbers[MAX_NUMBER + 1] = {0};
    while (calledCount < MAX_NUMBER) {
        int number = rand() % MAX_NUMBER + 1;
        if (!calledNumbers[number]) {
            calledNumbers[number] = 1;
            printf("Number called: %d\n", number);
            markNumber(card, number);
            calledCount++;
            printCard(card);
            if (checkBingo(card)) {
                printf("Bingo! You've won!\n");
                return;
            }
        }
    }
}

int main() {
    BingoCard card;
    initializeCard(&card);
    printCard(&card);
    printf("Let the Bingo game begin!\n");
    callNumbers(&card);
    return 0;
}