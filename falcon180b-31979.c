//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DICE 6
#define NUM_SIDES 6

// Function to roll a single die
int roll_die() {
    return rand() % NUM_SIDES + 1;
}

// Function to roll multiple dice and return the sum
int roll_dice(int num_dice) {
    int sum = 0;
    for (int i = 0; i < num_dice; i++) {
        sum += roll_die();
    }
    return sum;
}

// Function to print the result of a dice roll
void print_result(int result) {
    printf("You rolled a %d!\n", result);
}

int main() {
    srand(time(NULL));

    // Roll 1 die
    int result = roll_die();
    print_result(result);

    // Roll 2 dice
    result = roll_dice(2);
    print_result(result);

    // Roll 3 dice
    result = roll_dice(3);
    print_result(result);

    // Roll 4 dice
    result = roll_dice(4);
    print_result(result);

    // Roll 5 dice
    result = roll_dice(5);
    print_result(result);

    // Roll 6 dice
    result = roll_dice(6);
    print_result(result);

    return 0;
}