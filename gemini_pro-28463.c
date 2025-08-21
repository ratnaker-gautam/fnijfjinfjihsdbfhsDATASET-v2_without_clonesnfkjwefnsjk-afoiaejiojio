//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DICES 5
#define SIDES 6

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array to store the dice rolls
    int rolls[DICES];

    // Roll the dice
    for (int i = 0; i < DICES; i++) {
        rolls[i] = rand() % SIDES + 1;
    }

    // Print the dice rolls
    printf("Dice rolls:\n");
    for (int i = 0; i < DICES; i++) {
        printf("%d ", rolls[i]);
    }

    // Calculate the sum of the dice rolls
    int sum = 0;
    for (int i = 0; i < DICES; i++) {
        sum += rolls[i];
    }

    // Print the sum of the dice rolls
    printf("\nSum: %d\n", sum);

    // Calculate the average of the dice rolls
    float average = (float)sum / DICES;

    // Print the average of the dice rolls
    printf("Average: %.2f\n", average);

    // Find the maximum dice roll
    int max = rolls[0];
    for (int i = 1; i < DICES; i++) {
        if (rolls[i] > max) {
            max = rolls[i];
        }
    }

    // Print the maximum dice roll
    printf("Maximum: %d\n", max);

    // Find the minimum dice roll
    int min = rolls[0];
    for (int i = 1; i < DICES; i++) {
        if (rolls[i] < min) {
            min = rolls[i];
        }
    }

    // Print the minimum dice roll
    printf("Minimum: %d\n", min);

    return 0;
}