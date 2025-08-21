//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int cols[5][15] = {
        {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15},
        {16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30},
        {31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45},
        {46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60},
        {61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75}
    };

    for (int i = 0; i < BINGO_SIZE; i++) {
        int selected[15] = {0}; // to track selected numbers
        for (int j = 0; j < BINGO_SIZE; j++) {
            int randNum;
            do {
                randNum = rand() % 15;
            } while (selected[randNum] == 1); // Ensure uniqueness in the selected column
            selected[randNum] = 1; // Mark this number as selected
            
            int number = cols[i][randNum] + (i * 15); // Adjust based on column index
            if (i == 2 && j == 2) { // Center square is a free space
                card[i][j] = 0;
            } else {
                card[i][j] = number;
            }
        }
    }
}

void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0)
                printf(" *  "); // Free space represented with *
            else
                printf("%-3d ", card[i][j]);
        }
        printf("\n");
    }
}

int checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        int rowCount = 0, colCount = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == -1) rowCount++;
            if (card[j][i] == -1) colCount++;
        }
        if (rowCount == BINGO_SIZE || colCount == BINGO_SIZE) return 1;
    }

    // Check diagonals
    int diag1 = 0, diag2 = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] == -1) diag1++;
        if (card[i][BINGO_SIZE - 1 - i] == -1) diag2++;
    }
    if (diag1 == BINGO_SIZE || diag2 == BINGO_SIZE) return 1;

    return 0;
}

void callNumber(int *calledNumbers, int *calledCount) {
    int number;
    do {
        number = rand() % MAX_NUMBER + 1;
    } while (calledNumbers[number - 1] != 0); // Ensure the number hasn't been called

    calledNumbers[number - 1] = 1; // Mark as called
    (*calledCount)++;
    printf("Number called: %d\n", number);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    int card[BINGO_SIZE][BINGO_SIZE] = {0};
    int calledNumbers[MAX_NUMBER] = {0};
    int calledCount = 0;

    generateBingoCard(card);
    printf("Your Bingo Card:\n");
    printBingoCard(card);

    while (1) {
        char choice;
        printf("Do you want to call a number? (y/n): ");
        scanf(" %c", &choice);

        if (choice == 'y' || choice == 'Y') {
            callNumber(calledNumbers, &calledCount);
            for (int i = 0; i < BINGO_SIZE; i++) {
                for (int j = 0; j < BINGO_SIZE; j++) {
                    if (card[i][j] == calledCount) {
                        card[i][j] = -1; // Mark called number as -1
                    }
                }
            }
            printf("Updated Bingo Card:\n");
            printBingoCard(card);
            if (checkBingo(card)) {
                printf("Bingo! You've won!\n");
                break;
            }
        } else if (choice == 'n' || choice == 'N') {
            printf("Thank you for playing!\n");
            break;
        } else {
            printf("Invalid input, please try again.\n");
        }
    }
    
    return 0;
}