//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and 6
int roll_dice() {
    return rand() % 6 + 1;
}

// Function to print the result of a dice roll
void print_roll(int roll) {
    printf("You rolled a %d!\n", roll);
}

// Function to handle multiple rolls
void multiple_rolls(int num_rolls) {
    int i;
    for (i = 0; i < num_rolls; i++) {
        int roll = roll_dice();
        print_roll(roll);
    }
}

int main() {
    srand(time(NULL));

    int choice;
    printf("Welcome to the Dice Roller!\n\n");
    printf("Please enter your choice:\n");
    printf("1. Roll once\n");
    printf("2. Roll multiple times\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            int roll = roll_dice();
            print_roll(roll);
            break;
        case 2:
            int num_rolls;
            printf("How many times do you want to roll? ");
            scanf("%d", &num_rolls);
            multiple_rolls(num_rolls);
            break;
        default:
            printf("Invalid choice.\n");
    }

    return 0;
}