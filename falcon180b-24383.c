//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DICE 1000
#define MAX_SIDES 100

// Function to generate a random number between min and max (inclusive)
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to roll a single die with the given number of sides
int roll_die(int sides) {
    return rand_int(1, sides);
}

// Function to roll multiple dice and return the sum
int roll_dice(int num_dice, int sides) {
    int sum = 0;
    for (int i = 0; i < num_dice; i++) {
        sum += roll_die(sides);
    }
    return sum;
}

// Function to roll multiple dice and return the highest value
int roll_highest(int num_dice, int sides) {
    int highest = roll_die(sides);
    for (int i = 1; i < num_dice; i++) {
        int roll = roll_die(sides);
        if (roll > highest) {
            highest = roll;
        }
    }
    return highest;
}

// Function to roll multiple dice and return the lowest value
int roll_lowest(int num_dice, int sides) {
    int lowest = roll_die(sides);
    for (int i = 1; i < num_dice; i++) {
        int roll = roll_die(sides);
        if (roll < lowest) {
            lowest = roll;
        }
    }
    return lowest;
}

// Function to roll multiple dice and return the total number of successes (rolls equal to or greater than the target value)
int roll_successes(int num_dice, int sides, int target) {
    int successes = 0;
    for (int i = 0; i < num_dice; i++) {
        int roll = roll_die(sides);
        if (roll >= target) {
            successes++;
        }
    }
    return successes;
}

int main() {
    srand(time(NULL));

    // Example usage of the dice rolling functions
    int num_dice = 3;
    int sides = 6;
    int sum = roll_dice(num_dice, sides);
    int highest = roll_highest(num_dice, sides);
    int lowest = roll_lowest(num_dice, sides);
    int successes = roll_successes(num_dice, sides, 4);

    printf("Rolling %d %d-sided dice:\n", num_dice, sides);
    printf("Sum: %d\n", sum);
    printf("Highest: %d\n", highest);
    printf("Lowest: %d\n", lowest);
    printf("Successes (>= 4): %d\n", successes);

    return 0;
}