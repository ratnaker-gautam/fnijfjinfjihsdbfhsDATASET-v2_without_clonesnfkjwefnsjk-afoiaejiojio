//MISTRAL-7B DATASET v1.0 Category: Dice Roller ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_DICE 1
#define MAX_DICE 6
#define NUM_DICE 3

int main(void) {
    int dice[NUM_DICE], i, sum = 0;
    char *message;

    srand(time(NULL)); // Seed the random number generator

    printf("Rolling the dice...\n");
    printf("You rolled: ");

    for (i = 0; i < NUM_DICE; i++) {
        dice[i] = rand() % (MAX_DICE + 1) + MIN_DICE;
        printf("%d ", dice[i]);
        sum += dice[i];
    }

    printf("\nThe sum is: %d\n", sum);

    // Generate a surprise message based on the dice rolls
    switch (sum) {
        case 3:
            message = "Wow, that's a low roll!";
            break;
        case 7:
            message = "Not bad! You got a lucky roll!";
            break;
        case 10:
            message = "Whoa, you rolled a critical hit!";
            break;
        case 11:
            message = "What in the world?! You rolled an impossible number!";
            break;
        case 12:
            message = "Congratulations! You rolled a perfect game!";
            break;
        default:
            message = "Your roll was neither remarkable nor disappointing.";
            break;
    }

    printf("%s\n", message);

    return 0;
}