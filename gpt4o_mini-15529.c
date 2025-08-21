//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DICE 10
#define MAX_SIDES 20

void printInstructions() {
    printf("Welcome to the C Dice Roller!\n");
    printf("You can roll different numbers of dice with various sides.\n");
    printf("Instructions:\n");
    printf("1. Enter the number of dice to roll (1 to %d).\n", MAX_DICE);
    printf("2. Enter the number of sides on each die (1 to %d).\n", MAX_SIDES);
    printf("3. Type 'exit' to quit the program.\n");
}

int rollDice(int numberOfDice, int sides) {
    int totalRoll = 0;
    for (int i = 0; i < numberOfDice; i++) {
        totalRoll += (rand() % sides) + 1; // +1 to make it 1 to sides
    }
    return totalRoll;
}

int isValidInput(const char *input, int min, int max) {
    int value = atoi(input);
    if (value >= min && value <= max) {
        return 1; // Valid input
    }
    return 0; // Invalid input
}

void getInput(char *input, size_t size) {
    fgets(input, size, stdin);
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0'; // Remove newline character
    }
}

int main() {
    srand(time(NULL)); // Initialize random number generator
    char input[10];
    int numDice, numSides;

    printInstructions();

    while (1) {
        printf("\nEnter number of dice (1 to %d): ", MAX_DICE);
        getInput(input, sizeof(input));

        if (strcmp(input, "exit") == 0) {
            break;
        }

        if (!isValidInput(input, 1, MAX_DICE)) {
            printf("Invalid number of dice. Please try again.\n");
            continue;
        }
        numDice = atoi(input);

        printf("Enter number of sides on each die (1 to %d): ", MAX_SIDES);
        getInput(input, sizeof(input));

        if (strcmp(input, "exit") == 0) {
            break;
        }

        if (!isValidInput(input, 1, MAX_SIDES)) {
            printf("Invalid number of sides. Please try again.\n");
            continue;
        }
        numSides = atoi(input);

        int result = rollDice(numDice, numSides);
        printf("You rolled %d dice with %d sides. Total: %d\n", numDice, numSides, result);
    }

    printf("Thank you for using the C Dice Roller. Goodbye!\n");
    return 0;
}