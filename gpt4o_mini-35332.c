//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

// Function to initialize a Bingo card
void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int marker[MAX_NUMBER + 1] = {0}; // To ensure unique numbers
    for (int col = 0; col < BINGO_SIZE; col++) {
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (col == 2 && row == 2) { // Free space in the middle
                card[row][col] = 0; // Free space is represented by 0
                continue;
            }
            int number;
            do {
                number = (rand() % (15)) + (col * 15) + 1; // Generate numbers as per Bingo rules
            } while (marker[number]); // Ensure no repetitions
            marker[number] = 1; // Mark this number as used
            card[row][col] = number; // Assign to card
        }
    }
}

// Function to print the Bingo card
void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\nYour Bingo Card:\n");
    printf("---------------------\n");
    printf(" B   I   N   G   O  \n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) // Free space
                printf(" *  ");
            else
                printf("%2d  ", card[row][col]);
        }
        printf("\n");
    }
    printf("---------------------\n");
}

// Function to mark a number on the card
void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark the number with 0
                return;
            }
        }
    }
}

// Function to check for Bingo
int checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        int rowCheck = 1;
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] != 0) {
                rowCheck = 0;
                break;
            }
        }
        if (rowCheck) return 1; // Found Bingo in row
    }
    for (int col = 0; col < BINGO_SIZE; col++) {
        int colCheck = 1;
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (card[row][col] != 0) {
                colCheck = 0;
                break;
            }
        }
        if (colCheck) return 1; // Found Bingo in column
    }
    // Check diagonal
    int diagCheck1 = 1, diagCheck2 = 1;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0) diagCheck1 = 0;
        if (card[i][BINGO_SIZE - 1 - i] != 0) diagCheck2 = 0;
    }
    if (diagCheck1 || diagCheck2) return 1; // Found Bingo in a diagonal
    return 0; // No Bingo
}

// Function to simulate calling numbers
void callNumbers(int card[BINGO_SIZE][BINGO_SIZE]) {
    int number, calledNumbers[MAX_NUMBER + 1] = {0};
    srand(time(NULL)); // Seed the random number generator

    while(1) {
        number = (rand() % MAX_NUMBER) + 1;
        if (calledNumbers[number] == 0) {
            calledNumbers[number] = 1; // Mark this number as called
            printf("Number called: %d\n", number);
            markNumber(card, number);
            printCard(card);
            if (checkBingo(card)) {
                printf("Bingo! You won!\n");
                break;
            }
            printf("Press Enter to call another number...\n");
            getchar(); // Wait for user input
        }
    }
}

int main() {
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    initializeCard(bingoCard);
    printCard(bingoCard);
    printf("Get ready to call out the numbers!\n");
    callNumbers(bingoCard);

    return 0;
}