//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_DICE 10
#define MAX_SIDES 20

void rollDice(int numDice, int numSides);
void displayRolls(int rolls[], int numRolls);
void showMenu();
int validateInput(const char* str);

int main() {
    srand(time(NULL));  // Seed random number generator
    char input[10];
    int numDice = 0;
    int numSides = 6;  // Default to 6-sided dice

    printf("Welcome to the Dynamic C Dice Roller!\n");

    while (1) {
        showMenu();

        printf("Enter the number of dice (1 to %d, or 0 to exit): ", MAX_DICE);
        fgets(input, sizeof(input), stdin);
        numDice = validateInput(input);

        if (numDice == 0) {
            printf("Exiting the Dice Roller. Goodbye!\n");
            break;  // Exit the loop
        } else if (numDice > MAX_DICE) {
            printf("Error: You can roll a maximum of %d dice!\n", MAX_DICE);
            continue;  // Invalid input, ask again
        }

        printf("Enter the number of sides for each die (from 4 to %d): ", MAX_SIDES);
        fgets(input, sizeof(input), stdin);
        numSides = validateInput(input);

        if (numSides < 4 || numSides > MAX_SIDES) {
            printf("Error: The number of sides must be between 4 and %d!\n", MAX_SIDES);
            continue;  // Invalid input, ask again
        }

        rollDice(numDice, numSides);
    }

    return 0;
}

void rollDice(int numDice, int numSides) {
    int rolls[MAX_DICE];
    int total = 0;

    printf("\nRolling %d dice with %d sides...\n", numDice, numSides);
    for (int i = 0; i < numDice; i++) {
        rolls[i] = (rand() % numSides) + 1;  // Roll the dice
        total += rolls[i];
    }

    displayRolls(rolls, numDice);
    printf("Total: %d\n\n", total);
}

void displayRolls(int rolls[], int numRolls) {
    printf("You rolled: ");
    for (int i = 0; i < numRolls; i++) {
        printf("%d", rolls[i]);
        if (i < numRolls - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

void showMenu() {
    printf("\n--- Dice Roller Menu ---\n");
    printf("Options:\n");
    printf("1. Roll dice\n");
    printf("2. Change settings\n");
    printf("3. Exit\n");
    printf("------------------------\n");
}

int validateInput(const char* str) {
    char* endptr;
    int value = strtol(str, &endptr, 10); // Convert string to long int

    if (*endptr != '\n' && *endptr != '\0') {
        // Invalid input: not a number
        printf("Invalid input! Please enter a number.\n");
        return -1;
    }

    return value;
}