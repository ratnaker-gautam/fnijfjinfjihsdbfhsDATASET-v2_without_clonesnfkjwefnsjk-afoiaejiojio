//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIES 1000
#define MAX_FACTOR 10
#define MIN_FACTOR 1

int alienInvasionProbability();

int main() {
    int tries = 0;
    int result;

    srand(time(NULL));

    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("This program will calculate the probability of an alien invasion occurring within the next year.\n");
    printf("Please note that this is a hypothetical scenario and should not be taken seriously.\n\n");

    while (tries < MAX_TRIES) {
        result = alienInvasionProbability();

        if (result == 0) {
            printf("There is no chance of an alien invasion occurring within the next year.\n");
            break;
        } else if (result == 1) {
            printf("There is a 100% chance of an alien invasion occurring within the next year.\n");
            break;
        } else {
            printf("The probability of an alien invasion occurring within the next year is %d%%.\n", result);
        }

        printf("Would you like to try again? (y/n): ");
        char choice;
        scanf("%c", &choice);

        if (choice!= 'y') {
            break;
        }

        tries++;
    }

    return 0;
}

int alienInvasionProbability() {
    int factor = rand() % MAX_FACTOR + MIN_FACTOR;

    if (factor == MIN_FACTOR) {
        return 0;
    } else if (factor == MAX_FACTOR) {
        return 1;
    } else {
        return alienInvasionProbability();
    }
}