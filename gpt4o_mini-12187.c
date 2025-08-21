//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define MAX_NUM 75

// Function prototypes
void generateCard(int card[SIZE][SIZE]);
void printCard(int card[SIZE][SIZE]);
int checkWin(int card[SIZE][SIZE]);

int main() {
    int bingoCard[SIZE][SIZE];
    int calledNumbers[MAX_NUM] = {0};
    int calledCount = 0;
    int number;
    
    // Seed for random number generation
    srand(time(NULL));
    
    // Welcome message
    printf("🎉🎉 Welcome to the Bingo Simulator! 🎉🎉\n");
    printf("Generating your Bingo card...\n");

    // Generate bingo card
    generateCard(bingoCard);
    
    // Main game loop
    while (1) {
        printf("\nYour Bingo Card:\n");
        printCard(bingoCard);
        
        printf("Checking for a win...\n");
        if (checkWin(bingoCard)) {
            printf("🎊🎊 BINGO! You win! 🎊🎊\n");
            break;
        }

        printf("Calling the next number... ");
        number = rand() % MAX_NUM + 1; // Generate a random number between 1 and 75
        printf("It's %d! 🎉\n", number);
        
        if (!calledNumbers[number - 1]) { // Check if the number has already been called
            calledNumbers[number - 1] = 1; // Mark the number as called
            // Mark it on the bingo card, if it exists
            for (int i = 0; i < SIZE; i++) {
                for (int j = 0; j < SIZE; j++) {
                    if (bingoCard[i][j] == number) {
                        bingoCard[i][j] = -1; // -1 will indicate that the number has been marked
                    }
                }
            }
            calledCount++;
            if (calledCount >= MAX_NUM) {
                printf("All numbers have been called, it's a tie!\n");
                break;
            }
        } else {
            printf("Number %d has already been called!\n", number);
        }
    }

    printf("Thank you for playing Bingo! Goodbye! 👋\n");
    return 0;
}

void generateCard(int card[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        int start = i * 15 + 1;    // Diagonal blocks for different ranges
        int end = start + 14;      // End of the range
        int numCount = 0;
        
        while (numCount < SIZE) {
            int num = rand() % (end - start + 1) + start; // Random number in range
            
            // Check for duplicates
            int found = 0;
            for (int j = 0; j < SIZE; j++) {
                if (card[j][i] == num) {
                    found = 1;
                    break;
                }
            }
            
            if (!found) {
                card[numCount][i] = num; // Place number in column
                numCount++;
            }
        }
    }
    
    card[SIZE / 2][SIZE / 2] = -1; // Free space in the center
}

void printCard(int card[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == -1) {
                printf(" X  "); // Marked number
            } else {
                printf("%2d  ", card[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

int checkWin(int card[SIZE][SIZE]) {
    // Check rows
    for (int i = 0; i < SIZE; i++) {
        int winRow = 1;
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] != -1) {
                winRow = 0;
                break;
            }
        }
        if (winRow) return 1;
    }

    // Check columns
    for (int i = 0; i < SIZE; i++) {
        int winCol = 1;
        for (int j = 0; j < SIZE; j++) {
            if (card[j][i] != -1) {
                winCol = 0;
                break;
            }
        }
        if (winCol) return 1;
    }

    // Check diagonals
    int winDiag1 = 1, winDiag2 = 1;
    for (int i = 0; i < SIZE; i++) {
        if (card[i][i] != -1) winDiag1 = 0;
        if (card[i][SIZE - 1 - i] != -1) winDiag2 = 0;
    }
    
    return winDiag1 || winDiag2;
}