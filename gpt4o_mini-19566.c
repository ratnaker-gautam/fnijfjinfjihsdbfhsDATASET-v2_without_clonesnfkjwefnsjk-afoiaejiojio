//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROLLS 100

typedef struct {
    int value;
    int count;
} DiceRoll;

void initializeDiceRolls(DiceRoll rolls[], int size) {
    for (int i = 0; i < size; i++) {
        rolls[i].value = i + 1;
        rolls[i].count = 0;
    }
}

void rollDice(DiceRoll rolls[], int size, int numberOfRolls) {
    for (int i = 0; i < numberOfRolls; i++) {
        int diceValue = rand() % size;
        rolls[diceValue].count++;
    }
}

void printRollResults(DiceRoll rolls[], int size) {
    printf("Dice Roll Results:\n");
    printf("--------------------\n");
    for (int i = 0; i < size; i++) {
        printf("Value %d rolled %d times\n", rolls[i].value, rolls[i].count);
    }
}

void displayStatistics(DiceRoll rolls[], int size) {
    int totalRolls = 0;
    for (int i = 0; i < size; i++) {
        totalRolls += rolls[i].count;
    }

    printf("\nStatistics:\n");
    printf("Total Rolls: %d\n", totalRolls);
    printf("Roll Distribution:\n");
    
    for (int i = 0; i < size; i++) {
        double frequency = (double) rolls[i].count / totalRolls * 100;
        printf("Value %d Frequency: %.2f%%\n", rolls[i].value, frequency);
    }
}

void printMenu() {
    printf("\n=== Dice Roller Menu ===\n");
    printf("1. Roll a 6-sided dice\n");
    printf("2. Roll an 8-sided dice\n");
    printf("3. Roll a 10-sided dice\n");
    printf("4. Roll a 20-sided dice\n");
    printf("5. Exit\n");
    printf("========================\n");
}

int main() {
    srand(time(NULL));
    int choice, numberOfRolls;
    
    DiceRoll rolls[20] = {0};
    initializeDiceRolls(rolls, 20);
    
    do {
        printMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= 4) {
            printf("How many times would you like to roll the dice? ");
            scanf("%d", &numberOfRolls);

            if (numberOfRolls < 1 || numberOfRolls > MAX_ROLLS) {
                printf("Please enter a valid number of rolls (1-%d).\n", MAX_ROLLS);
                continue;
            }

            int diceSides = 0;
            switch (choice) {
                case 1: diceSides = 6; break;
                case 2: diceSides = 8; break;
                case 3: diceSides = 10; break;
                case 4: diceSides = 20; break;
            }

            rollDice(rolls, diceSides, numberOfRolls);
            printRollResults(rolls, diceSides);
            displayStatistics(rolls, diceSides);
            
            // Reset roll counts for next round
            initializeDiceRolls(rolls, diceSides);
        } else if (choice != 5) {
            printf("Invalid choice, please try again.\n");
        }
        
    } while (choice != 5);
    
    printf("Thank you for using the Dice Roller. Goodbye!\n");
    return 0;
}