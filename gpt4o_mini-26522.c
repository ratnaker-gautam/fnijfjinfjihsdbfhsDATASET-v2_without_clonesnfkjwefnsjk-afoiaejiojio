//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5

// Function prototypes
void displayCard(int card[BINGO_SIZE][BINGO_SIZE]);
void generateCard(int card[BINGO_SIZE][BINGO_SIZE]);
void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number);
int checkBingo(int card[BINGO_SIZE][BINGO_SIZE]);

int main() {
    int card[BINGO_SIZE][BINGO_SIZE] = {0};
    int number, isBingo = 0;

    srand(time(0)); // Seed random number generator

    printf("💖 Welcome to the Romantic Bingo Game! 💖\n");
    printf("May this game fill your heart with joy and laughter!\n\n");
    
    generateCard(card);
    displayCard(card);

    while (!isBingo) {
        printf("💖 Calling out a number, my love... 💖\n");
        number = rand() % 75 + 1; // Generate a number between 1 and 75
        printf("🌟 Number called: %d 🌟\n", number);
        
        markNumber(card, number);
        displayCard(card);
        
        isBingo = checkBingo(card);
        
        if (isBingo) {
            printf("🌹💖 Congratulations! You've got BINGO! 💖🌹\n");
            printf("Your heart must be fluttering, just like mine! 🥰\n");
        } else {
            printf("Oh darling, keep your heart warm for the next call! ❤️\n\n");
        }
    }
    
    return 0;
}

void generateCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[75] = {0};

    // Generate unique numbers for the bingo card
    for (int col = 0; col < BINGO_SIZE; col++) {
        int rangeStart = col * 15 + 1;
        int rangeEnd = rangeStart + 14;

        for (int row = 0; row < BINGO_SIZE; row++) {
            int num;
            do {
                num = rand() % (rangeEnd - rangeStart + 1) + rangeStart;
            } while (numbers[num - 1]); // Ensure uniqueness

            numbers[num - 1] = 1; // Mark this number as used
            card[row][col] = num; // Place number in card
        }
    }
    card[2][2] = 0; // Free space in the center of the card
}

void displayCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("🦋 Your Bingo Card 🌼\n");
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card[row][col]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark number as found
                printf("🎊 Number %d marked with love! 🎊\n", number);
            }
        }
    }
}

int checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        // Check rows and columns
        if ((card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 && card[i][3] == 0 && card[i][4] == 0) ||
            (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 && card[3][i] == 0 && card[4][i] == 0)) {
            return 1; // Bingo found
        }
    }
    // Check diagonals
    if ((card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && card[3][3] == 0 && card[4][4] == 0) ||
        (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && card[3][1] == 0 && card[4][0] == 0)) {
        return 1; // Bingo found
    }
    
    return 0; // No Bingo
}