//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function Prototypes
int roll_dice(int sides);
int get_random_number(int min, int max);
float calculate_tax(float income);

int main() {
    srand(time(0)); // Seed the random number generator with the current time

    int num_rolls = get_random_number(1, 6);
    int highest_roll = 0;

    for (int i = 0; i < num_rolls; i++) {
        int roll = roll_dice(6);
        if (roll > highest_roll) {
            highest_roll = roll;
        }
    }

    printf("The highest roll out of %d rolls is %d.\n", num_rolls, highest_roll);

    return 0;
}

// Rolls a dice with the given number of sides and returns the result
int roll_dice(int sides) {
    return rand() % sides + 1;
}

// Returns a random integer between min and max, inclusive
int get_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Calculates the tax owed on the given income using a medieval tax system
// 0% tax on incomes below 100 gold pieces
// 10% tax on incomes between 100 and 500 gold pieces
// 20% tax on incomes above 500 gold pieces
float calculate_tax(float income) {
    if (income < 100.0) {
        return 0.0;
    } else if (income >= 100.0 && income < 500.0) {
        return income * 0.1;
    } else {
        return income * 0.2;
    }
}