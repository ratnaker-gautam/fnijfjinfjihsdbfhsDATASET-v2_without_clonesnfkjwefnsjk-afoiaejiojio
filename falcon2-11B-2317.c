//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Function to generate a random number between 1 and 75
int getRandomNumber() {
    return rand() % 75 + 1;
}

// Function to check if a number is in a given array
int isInArray(int number, int* array, int size) {
    for (int i = 0; i < size; i++) {
        if (array[i] == number) {
            return 1;
        }
    }
    return 0;
}

// Function to check if the bingo card is full
int isBingo(int* card, int size) {
    for (int i = 0; i < size; i++) {
        if (card[i] == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int card[5][5] = {
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 }
    };

    // Generate random numbers for the bingo game
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            int number = getRandomNumber();
            card[i][j] = number;
        }
    }

    // Print the bingo card
    printf("Bingo Card:\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }

    // Check if the bingo card is full
    int bingo = isBingo(card, 5);
    if (bingo == 1) {
        printf("Bingo!\n");
    } else {
        printf("No bingo\n");
    }

    return 0;
}