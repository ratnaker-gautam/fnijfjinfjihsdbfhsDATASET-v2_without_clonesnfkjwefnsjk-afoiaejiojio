//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DICE 6
#define NUM_SIDES 6

// Function to roll a single die
int roll_die() {
    return rand() % NUM_SIDES + 1;
}

// Function to roll all dice
void roll_dice(int dice_values[]) {
    for (int i = 0; i < NUM_DICE; i++) {
        dice_values[i] = roll_die();
    }
}

// Function to print the dice values
void print_dice(int dice_values[]) {
    for (int i = 0; i < NUM_DICE; i++) {
        printf("%d ", dice_values[i]);
    }
    printf("\n");
}

// Function to calculate the sum of all dice values
int calculate_sum(int dice_values[]) {
    int sum = 0;
    for (int i = 0; i < NUM_DICE; i++) {
        sum += dice_values[i];
    }
    return sum;
}

int main() {
    // Seed the random number generator with the current time
    srand(time(NULL));

    // Initialize the dice values array
    int dice_values[NUM_DICE];

    // Roll the dice
    roll_dice(dice_values);

    // Print the dice values
    printf("Rolling the dice...\n");
    print_dice(dice_values);

    // Calculate the sum of all dice values
    int sum = calculate_sum(dice_values);

    // Print the sum
    printf("The sum of all dice values is: %d\n", sum);

    return 0;
}