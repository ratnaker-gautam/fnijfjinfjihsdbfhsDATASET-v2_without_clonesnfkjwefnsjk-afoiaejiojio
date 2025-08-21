//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and 90
int generateRandomNumber() {
    return rand() % 90 + 1;
}

// Function to check if a number is in an array
int checkArray(int number, int array[], int size) {
    for (int i = 0; i < size; i++) {
        if (array[i] == number) {
            return 1;
        }
    }
    return 0;
}

// Function to generate a unique bingo card
int generateBingoCard(int card[][9]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 9; j++) {
            int number;
            do {
                number = generateRandomNumber();
            } while (checkArray(number, card[i], 9));
            card[i][j] = number;
        }
    }
}

// Function to print a bingo card
void printBingoCard(int card[][9]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%2d ", card[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a bingo card has won
int checkBingoCard(int card[][9], int numbers[]) {
    // Check rows
    for (int i = 0; i < 5; i++) {
        int count = 0;
        for (int j = 0; j < 9; j++) {
            if (checkArray(card[i][j], numbers, 90)) {
                count++;
            }
        }
        if (count == 5) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < 9; i++) {
        int count = 0;
        for (int j = 0; j < 5; j++) {
            if (checkArray(card[j][i], numbers, 90)) {
                count++;
            }
        }
        if (count == 5) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0;
    for (int i = 0; i < 5; i++) {
        if (checkArray(card[i][i], numbers, 90)) {
            count1++;
        }
    }
    if (count1 == 5) {
        return 1;
    }

    int count2 = 0;
    for (int i = 0; i < 5; i++) {
        if (checkArray(card[i][8 - i], numbers, 90)) {
            count2++;
        }
    }
    if (count2 == 5) {
        return 1;
    }

    return 0;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a bingo card
    int card[5][9];
    generateBingoCard(card);

    // Print the bingo card
    printf("Your bingo card:\n");
    printBingoCard(card);

    // Generate the winning numbers
    int numbers[90];
    for (int i = 0; i < 90; i++) {
        int number;
        do {
            number = generateRandomNumber();
        } while (checkArray(number, numbers, 90));
        numbers[i] = number;
    }

    // Play the game
    int won = 0;
    for (int i = 0; i < 90; i++) {
        // Check if the card has won
        if (checkBingoCard(card, numbers)) {
            won = 1;
            break;
        }

        // Print the next number
        printf("Next number: %d\n", numbers[i]);
    }

    // Print the winning message
    if (won) {
        printf("Congratulations! You won!\n");
    } else {
        printf("Sorry, you lost.\n");
    }

    return 0;
}