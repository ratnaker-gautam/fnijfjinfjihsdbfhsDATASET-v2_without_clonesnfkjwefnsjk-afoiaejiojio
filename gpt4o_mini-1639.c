//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 5
#define MAX_NUMBER 75

// Function to initialize the Bingo card
void initializeCard(int card[SIZE][SIZE]) {
    // Create a 2D array for Bingo card
    int numbers[MAX_NUMBER] = {0};
    int count = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int num;
            do {
                num = (rand() % MAX_NUMBER) + 1;  // Generate numbers 1-75
            } while (numbers[num - 1] != 0);  // Ensure no duplicates
            numbers[num - 1] = 1;  // Mark as used
            card[i][j] = num;  // Assign to Bingo card
        }
    }
    card[SIZE / 2][SIZE / 2] = 0; // Free space
}

// Function to display the Bingo card
void displayCard(int card[SIZE][SIZE]) {
    printf("\nYour Bingo Card:\n");
    printf("---------------------\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == 0) {
                printf("  *  ");
            } else {
                printf("%-4d ", card[i][j]);
            }
        }
        printf("\n");
    }
    printf("---------------------\n");
}

// Function to check for Bingo
bool checkBingo(int card[SIZE][SIZE]) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        bool rowBingo = true;
        bool colBingo = true;
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] != 0) rowBingo = false;
            if (card[j][i] != 0) colBingo = false;
        }
        if (rowBingo || colBingo) return true;
    }
    
    // Check diagonals
    bool diag1Bingo = true, diag2Bingo = true;
    for (int i = 0; i < SIZE; i++) {
        if (card[i][i] != 0) diag1Bingo = false;
        if (card[i][SIZE - 1 - i] != 0) diag2Bingo = false;
    }
    return diag1Bingo || diag2Bingo;
}

// Function to draw a random number
int drawNumber(int drawnNumbers[MAX_NUMBER]) {
    int number;
    do {
        number = (rand() % MAX_NUMBER) + 1;
    } while (drawnNumbers[number - 1] != 0);
    drawnNumbers[number - 1] = 1;  // Mark number as drawn
    return number;
}

// Function to mark the drawn number in the Bingo card
void markNumber(int card[SIZE][SIZE], int number) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0;  // Marking the number
            }
        }
    }
}

int main() {
    srand(time(NULL));  // Seed random number generator
    int card[SIZE][SIZE];
    int drawnNumbers[MAX_NUMBER] = {0};
    char choice;

    printf("Welcome to the Bingo Simulator!\n");
  
    do {
        initializeCard(card);
        displayCard(card);

        do {
            int drawn = drawNumber(drawnNumbers);
            printf("\nDrawn Number: %d\n", drawn);
            markNumber(card, drawn);
            displayCard(card);

            if (checkBingo(card)) {
                printf("Bingo! You've won!\n");
                break;
            }
            printf("Do you want to continue drawing? (y/n): ");
            scanf(" %c", &choice);
        } while(choice == 'y' || choice == 'Y');

        printf("Do you want to play another round? (y/n): ");
        scanf(" %c", &choice);
    } while(choice == 'y' || choice == 'Y');

    printf("Thanks for playing!\n");
    return 0;
}