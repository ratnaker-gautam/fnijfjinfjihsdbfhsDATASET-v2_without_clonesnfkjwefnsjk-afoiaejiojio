//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DICE 1000
#define MIN_VALUE 1
#define MAX_VALUE 6

// Function to generate a random number between min and max (inclusive)
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to roll a single dice and return the result
int roll_dice() {
    return rand_int(MIN_VALUE, MAX_VALUE);
}

// Function to roll multiple dice and return the total result
int roll_dice_multiple(int num_dice) {
    int result = 0;
    for (int i = 0; i < num_dice; i++) {
        result += roll_dice();
    }
    return result;
}

// Function to roll a dice with a specified number of sides
int roll_dice_sides(int num_sides) {
    return rand_int(1, num_sides);
}

// Function to roll multiple dice with a specified number of sides and return the total result
int roll_dice_sides_multiple(int num_sides, int num_dice) {
    int result = 0;
    for (int i = 0; i < num_dice; i++) {
        result += roll_dice_sides(num_sides);
    }
    return result;
}

int main() {
    srand(time(NULL));

    // Example usage
    int num_dice = 3;
    int num_sides = 10;
    int result = roll_dice_sides_multiple(num_sides, num_dice);
    printf("Rolling %d %d-sided dice: %d\n", num_dice, num_sides, result);

    return 0;
}