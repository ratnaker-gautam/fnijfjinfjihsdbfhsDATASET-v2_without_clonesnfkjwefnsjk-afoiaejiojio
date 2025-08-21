//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define NUMBERS 75

// Function to initialize the bingo card
void initBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int nums[NUMBERS] = {0};
    for (int i = 1; i <= NUMBERS; i++)
        nums[i - 1] = i;

    // Shuffle the numbers
    for (int i = 0; i < NUMBERS; i++) {
        int j = rand() % NUMBERS;
        int temp = nums[i];
        nums[i] = nums[j];
        nums[j] = temp;
    }

    // Fill the Bingo card
    for (int col = 0; col < BINGO_SIZE; col++) {
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (col == 2 && row == 2) {
                card[row][col] = 0;  // Free space
            } else {
                card[row][col] = nums[col * BINGO_SIZE + row + (col > 2 ? 1 : 0)]; // Adjusting for the free space
            }
        }
    }
}

// Function to print the bingo card
void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *  ");  // Free space marker
            } else {
                printf("%2d  ", card[row][col]);
            }
        }
        printf("\n");
    }
}

// Function to mark a number on the Bingo card
int markNumber(int card[BINGO_SIZE][BINGO_SIZE], int num) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == num) {
                card[row][col] = -1; // Mark as called
                return 1;
            }
        }
    }
    return 0; // Number not found
}

// Function to check for Bingo
int checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card[i][0] == -1 && card[i][1] == -1 && card[i][2] == -1 && card[i][3] == -1 && card[i][4] == -1) ||
            (card[0][i] == -1 && card[1][i] == -1 && card[2][i] == -1 && card[3][i] == -1 && card[4][i] == -1)) {
            return 1; // Bingo found!
        }
    }

    // Check diagonals
    if ((card[0][0] == -1 && card[1][1] == -1 && card[2][2] == -1 && card[3][3] == -1 && card[4][4] == -1) ||
        (card[0][4] == -1 && card[1][3] == -1 && card[2][2] == -1 && card[3][1] == -1 && card[4][0] == -1)) {
        return 1; // Bingo found!
    }
    
    return 0; // No Bingo
}

// Function to simulate calling numbers
void callNumbers(int card[BINGO_SIZE][BINGO_SIZE]) {
    int calledNumbers[NUMBERS] = {0};
    int calledCount = 0;
    while (calledCount < NUMBERS) {
        int num = rand() % NUMBERS + 1;
        if (!calledNumbers[num - 1]) {
            printf("Calling number: %2d\n", num);
            calledNumbers[num - 1] = 1;
            if (markNumber(card, num)) {
                printf("Number %2d marked!\n", num);
            } else {
                printf("Number %2d was not on your card!\n", num);
            }
            printBingoCard(card);
            if (checkBingo(card)) {
                printf("BINGO! You've won!! 🎉🎊\n");
                return;
            }
            calledCount++;
        }
    }
    printf("All numbers called without a win. Better luck next time! 😊\n");
}

int main() {
    srand(time(NULL));
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    
    initBingoCard(bingoCard);
    printf("Welcome to the Bingo Game! Let's have some fun!\n");
    printf("Your Bingo card is ready:\n");
    printBingoCard(bingoCard);
    
    printf("Let's start calling numbers! 🎤\n");
    callNumbers(bingoCard);
    
    return 0;
}