//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5

// Function to initialize the Bingo card with unique random numbers
void initializeBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[75];
    for (int i = 0; i < 75; i++) {
        numbers[i] = i + 1;
    }
    
    // Shuffling the numbers array
    for (int i = 0; i < 75; i++) {
        int j = rand() % 75;
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    // Fill the Bingo card with the first 25 numbers from the shuffled array
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            card[i][j] = numbers[i * BINGO_SIZE + j];
        }
    }
    card[2][2] = 0; // Free space
}

// Function to print the Bingo card
void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    printf("---------------------\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Function to mark the number on the Bingo card
void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Mark the number as '0' (which represents the free space)
            }
        }
    }
}

// Function to check for Bingo
bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 && card[i][3] == 0 && card[i][4] == 0) ||
            (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 && card[3][i] == 0 && card[4][i] == 0)) {
            return true;
        }
    }
    // Check diagonals
    if ((card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && card[3][3] == 0 && card[4][4] == 0) ||
        (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && card[3][1] == 0 && card[4][0] == 0)) {
        return true;
    }
    return false;
}

int main() {
    srand(time(NULL));
    
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    initializeBingoCard(bingoCard);
    
    printBingoCard(bingoCard);
    
    int calledNumber;
    printf("Let's play Bingo!\n");
    while (true) {
        printf("Enter a number (1-75) to call or 0 to quit: ");
        scanf("%d", &calledNumber);
        
        if (calledNumber == 0) {
            printf("Thanks for playing!\n");
            break;
        }
        
        if (calledNumber < 1 || calledNumber > 75) {
            printf("Invalid number. Please enter a number between 1 and 75.\n");
            continue;
        }
        
        markNumber(bingoCard, calledNumber);
        printBingoCard(bingoCard);
        
        if (checkBingo(bingoCard)) {
            printf("Bingo! You've won!\n");
            break;
        }
    }

    return 0;
}