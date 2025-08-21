//MISTRAL-7B DATASET v1.0 Category: Dice Roller ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_DIE_SIDE 1
#define MAX_DIE_SIDE 6

void rollDice(int *number) {
    *number = rand() % (MAX_DIE_SIDE - MIN_DIE_SIDE + 1) + MIN_DIE_SIDE;
}

void printResult(int number) {
    switch (number) {
        case 1:
            printf("You rolled a %d! It's a One, remember it! \n", number);
            break;
        case 2:
            printf("You rolled a %d! It's a Two, that's nice! \n", number);
            break;
        case 3:
            printf("You rolled a %d! It's a Three, keep trying! \n", number);
            break;
        case 4:
            printf("You rolled a %d! It's a Four, that's cool! \n", number);
            break;
        case 5:
            printf("You rolled a %d! It's a Five, not bad! \n", number);
            break;
        case 6:
            printf("You rolled a %d! It's a Six, wow! \n", number);
            break;
        default:
            printf("Something went terribly wrong! Roll again! \n");
            break;
    }
}

int main() {
    int dieResult;

    srand(time(NULL));

    printf("Welcome to the C Dice Roller! Press enter to roll the dice.\n");
    getchar();

    rollDice(&dieResult);
    printResult(dieResult);

    return 0;
}