//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROLL_COUNT 10
#define SIDES 6

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear screen
}

void printRollResults(int rolls[], int size) {
    printf("Roll Results:\n");
    for (int i = 0; i < size; i++) {
        printf("Roll %2d: %d\n", i + 1, rolls[i]);
    }
}

void printStatistics(int rolls[], int size) {
    int frequency[SIDES + 1] = {0};
    double average = 0.0;

    for (int i = 0; i < size; i++) {
        frequency[rolls[i]]++;
        average += rolls[i];
    }
    average /= size;

    printf("\nStatistics:\n");
    printf("Average Roll: %.2f\n", average);
    printf("Frequency:\n");
    for (int i = 1; i <= SIDES; i++) {
        printf("Side %d: %d times\n", i, frequency[i]);
    }
}

void rollDice(int rolls[], int size) {
    for (int i = 0; i < size; i++) {
        rolls[i] = (rand() % SIDES) + 1;
    }
}

void waitForUserInput() {
    printf("Press Enter to continue...");
    while (getchar() != '\n');
}

int main() {
    int rolls[ROLL_COUNT];
    char choice;

    srand(time(NULL));

    do {
        clearScreen();
        rollDice(rolls, ROLL_COUNT);
        printRollResults(rolls, ROLL_COUNT);
        printStatistics(rolls, ROLL_COUNT);

        printf("\nWould you like to roll again? (y/n): ");
        choice = getchar();
        while(getchar() != '\n'); // clear the input buffer

    } while (choice == 'y' || choice == 'Y');

    printf("Thanks for using the dice roller!\n");
    return 0;
}