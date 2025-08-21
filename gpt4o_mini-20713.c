//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[75];
    for (int i = 0; i < 75; i++) {
        numbers[i] = i + 1;
    }
    
    // Shuffle the numbers
    for (int i = 0; i < 75; i++) {
        int randIndex = rand() % 75;
        int temp = numbers[i];
        numbers[i] = numbers[randIndex];
        numbers[randIndex] = temp;
    }
    
    // Fill the card with unique numbers
    int index = 0;
    for (int j = 0; j < BINGO_SIZE; j++) {
        for (int k = 0; k < BINGO_SIZE; k++) {
            if (j == 2 && k == 2) { // Free space in the center
                card[j][k] = 0;
            } else {
                card[j][k] = numbers[index++];
            }
        }
    }
}

void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0) {
                printf("*   "); // Free space
            } else {
                printf("%-3d ", card[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = -1; // Marked space
            }
        }
    }
}

int checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns for Bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        int rowCount = 0;
        int colCount = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == -1) rowCount++;
            if (card[j][i] == -1) colCount++;
        }
        if (rowCount == BINGO_SIZE || colCount == BINGO_SIZE) {
            return 1; // Bingo found
        }
    }

    // Check diagonals for Bingo
    int diagCount1 = 0, diagCount2 = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] == -1) diagCount1++;
        if (card[i][BINGO_SIZE - 1 - i] == -1) diagCount2++;
    }
    if (diagCount1 == BINGO_SIZE || diagCount2 == BINGO_SIZE) {
        return 1; // Bingo found
    }

    return 0; // No Bingo
}

void playBingo() {
    srand(time(NULL));
    int card[BINGO_SIZE][BINGO_SIZE];
    int calledNumbers[75] = {0};
    int calledIndex = 0;
    
    initializeCard(card);
    printf("Welcome to the Bingo Game!\n");
    printCard(card);
    
    while (1) {
        int drawnNumber = rand() % 75 + 1; // Generate a number between 1 and 75
        
        // Ensure unique numbers for the game
        while (calledNumbers[drawnNumber - 1]) {
            drawnNumber = rand() % 75 + 1;
        }
        calledNumbers[drawnNumber - 1] = 1; // Mark number as called
        
        printf("The drawn number is: %d!\n", drawnNumber);
        markNumber(card, drawnNumber);
        printCard(card);
        
        if (checkBingo(card)) {
            printf("Bingo! You have won the game!\n");
            break;
        }
        
        printf("Keep playing! Next number coming up...\n\n");
    }
}

int main() {
    playBingo();
    return 0;
}