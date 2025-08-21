//Code Llama-13B DATASET v1.0 Category: Dice Roller ; Style: cheerful
/*
 * Unique C Dice Roller example program in a cheerful style
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Roll the dice
    int dice1 = rand() % 6 + 1;
    int dice2 = rand() % 6 + 1;

    // Print the result
    printf("You rolled a %d and a %d! That's a total of %d!\n", dice1, dice2, dice1 + dice2);

    // Check for a natural 7
    if (dice1 == 7 || dice2 == 7) {
        printf("Congratulations, you rolled a natural 7!\n");
    }

    // Check for a natural 11
    if (dice1 + dice2 == 11) {
        printf("Congratulations, you rolled a natural 11!\n");
    }

    // Check for a natural 12
    if (dice1 + dice2 == 12) {
        printf("Congratulations, you rolled a natural 12!\n");
    }

    // Check for a natural 13
    if (dice1 + dice2 == 13) {
        printf("Congratulations, you rolled a natural 13!\n");
    }

    // Check for a natural 14
    if (dice1 + dice2 == 14) {
        printf("Congratulations, you rolled a natural 14!\n");
    }

    // Check for a natural 15
    if (dice1 + dice2 == 15) {
        printf("Congratulations, you rolled a natural 15!\n");
    }

    // Check for a natural 16
    if (dice1 + dice2 == 16) {
        printf("Congratulations, you rolled a natural 16!\n");
    }

    // Check for a natural 17
    if (dice1 + dice2 == 17) {
        printf("Congratulations, you rolled a natural 17!\n");
    }

    // Check for a natural 18
    if (dice1 + dice2 == 18) {
        printf("Congratulations, you rolled a natural 18!\n");
    }

    // Check for a natural 19
    if (dice1 + dice2 == 19) {
        printf("Congratulations, you rolled a natural 19!\n");
    }

    // Check for a natural 20
    if (dice1 + dice2 == 20) {
        printf("Congratulations, you rolled a natural 20!\n");
    }

    return 0;
}