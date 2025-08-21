//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DICE 5
#define MAX_SIDES 20

void printInstructions() {
    printf("Welcome to the Ultimate C Dice Roller!\n");
    printf("You can roll up to %d dice, with each die having up to %d sides.\n", MAX_DICE, MAX_SIDES);
    printf("Enter 'q' at any time to quit.\n");
    printf("Let's get rolling!\n");
}

int rollDie(int sides) {
    return (rand() % sides) + 1; // Roll a die with a given number of sides
}

void rollDice(int numDice, int sides) {
    printf("Rolling %d dice with %d sides...\n", numDice, sides);
    for (int i = 0; i < numDice; i++) {
        printf("Die %d: %d\n", i + 1, rollDie(sides));
    }
    printf("\n");
}

int getInput() {
    char input[10];
    int num;

    printf("Enter the number of dice to roll (1-%d): ", MAX_DICE);
    fgets(input, sizeof(input), stdin);
    if (input[0] == 'q') {
        return -1; // Signal to quit
    }
    num = atoi(input);

    if (num < 1 || num > MAX_DICE) {
        printf("Invalid input. Please enter a number between 1 and %d.\n", MAX_DICE);
        return getInput(); // Prompt for input again
    }
    return num;
}

int getNumSides() {
    char input[10];
    int sides;

    printf("Enter the number of sides on the dice (1-%d): ", MAX_SIDES);
    fgets(input, sizeof(input), stdin);
    if (input[0] == 'q') {
        return -1; // Signal to quit
    }
    sides = atoi(input);

    if (sides < 1 || sides > MAX_SIDES) {
        printf("Invalid input. Please enter a number between 1 and %d.\n", MAX_SIDES);
        return getNumSides(); // Prompt for input again
    }
    return sides;
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    
    printInstructions();
    
    while (1) {
        int numDice = getInput();
        if (numDice == -1) break; // Exit on 'q'

        int sides = getNumSides();
        if (sides == -1) break; // Exit on 'q'

        rollDice(numDice, sides);
    }
    
    printf("Thank you for using the Ultimate C Dice Roller! Goodbye!\n");
    return 0;
}