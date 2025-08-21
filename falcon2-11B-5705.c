//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and 75
int randNum(int min, int max) {
    srand(time(0));
    return (rand() % (max - min + 1) + min);
}

// Function to generate a Bingo card with 25 random numbers
void generateCard(int *card, int size) {
    for (int i = 0; i < size; i++) {
        card[i] = randNum(1, 75);
    }
}

// Function to print a Bingo card
void printCard(int *card, int size) {
    printf("Bingo Card:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", card[i]);
    }
    printf("\n");
}

// Function to mark off a number on the Bingo card
void markNum(int *card, int size, int num) {
    for (int i = 0; i < size; i++) {
        if (card[i] == num) {
            card[i] = 0;
            printf("Marked %d\n", num);
            return;
        }
    }
    printf("Number not found\n");
}

// Function to check if the player has won the game
int isWinner(int *card, int size, int num) {
    for (int i = 0; i < size; i++) {
        if (card[i] == 0) {
            return 0;
        }
    }
    for (int i = 0; i < size; i++) {
        for (int j = i + 1; j < size; j++) {
            if (card[i] == num && card[j] == num) {
                return 1;
            }
        }
    }
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (card[i] == num && card[j] == num) {
                return 1;
            }
        }
    }
    return 0;
}

// Main function
int main() {
    int card[25];
    int size = 25;
    int num;

    // Generate a random Bingo card
    generateCard(card, size);

    // Print the Bingo card
    printf("Generated Bingo Card:\n");
    printCard(card, size);

    // Ask the user to input a number to mark off
    printf("Enter a number to mark off (0 to exit): ");
    scanf("%d", &num);

    while (num!= 0) {
        // Mark off the number
        markNum(card, size, num);

        // Check if the player has won
        if (isWinner(card, size, num)) {
            printf("Congratulations! You have won the game!\n");
            break;
        }

        // Ask the user to input another number
        printf("Enter a number to mark off (0 to exit): ");
        scanf("%d", &num);
    }

    // Print the final Bingo card
    printf("\nFinal Bingo Card:\n");
    printCard(card, size);

    return 0;
}