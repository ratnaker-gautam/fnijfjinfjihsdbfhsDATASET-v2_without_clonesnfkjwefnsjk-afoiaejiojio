//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIDES 20
#define MAX_DICE 10

void printInstructions() {
    printf("Welcome to the Dice Roller program!\n");
    printf("You can roll multiple dice with different sides.\n");
    printf("Enter the number of dice followed by the number of sides.\n");
    printf("Format: <number_of_dice>d<number_of_sides> (e.g., 2d6 for rolling 2 six-sided dice)\n");
    printf("Type 'exit' to quit the program.\n\n");
}

int rollDice(int sides) {
    return (rand() % sides) + 1; // Returns a random number between 1 and sides
}

void rollMultipleDice(int numberOfDice, int sides) {
    int total = 0;
    printf("Rolling %d d%d: ", numberOfDice, sides);
    for (int i = 0; i < numberOfDice; i++) {
        int roll = rollDice(sides);
        total += roll;
        printf("%d ", roll);
    }
    printf("=> Total: %d\n", total);
}

int parseInput(const char *input, int *numberOfDice, int *sides) {
    char *delimiter = strchr(input, 'd');
    if (delimiter == NULL) {
        return 0; // Invalid format
    }
    
    *delimiter = '\0'; // Split the string
    *numberOfDice = atoi(input);
    *sides = atoi(delimiter + 1);
    
    return (*numberOfDice > 0 && *numberOfDice <= MAX_DICE && *sides > 0 && *sides <= MAX_SIDES);
}

int main() {
    srand(time(NULL)); // Seed random number generator
    char input[100];
    int numberOfDice, sides;

    printInstructions();

    while (1) {
        printf("Enter your roll (or 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        if (strcmp(input, "exit") == 0) {
            break; // Exit the loop
        }

        if (parseInput(input, &numberOfDice, &sides)) {
            rollMultipleDice(numberOfDice, sides);
        } else {
            printf("Invalid input format. Please try again.\n");
        }
    }

    printf("Thank you for using the Dice Roller program! Goodbye!\n");
    return 0;
}