//Falcon-180B DATASET v1.0 Category: Game ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int randInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print a given string with a delay of 100ms
void printWithDelay(char* str) {
    for (int i = 0; i < strlen(str); i++) {
        printf("%c", str[i]);
        fflush(stdout);
        usleep(100000);
    }
}

int main() {
    // Seed the random number generator with the current time
    srand(time(0));

    // Define the game rules
    int min = 1;
    int max = 6;
    int numRolls = 3;

    // Roll the dice
    int roll1 = randInt(min, max);
    int roll2 = randInt(min, max);
    int roll3 = randInt(min, max);

    // Print the results
    printf("You rolled: ");
    printWithDelay("1: ");
    printf("%d\n", roll1);
    printWithDelay("2: ");
    printf("%d\n", roll2);
    printWithDelay("3: ");
    printf("%d\n", roll3);

    // Determine the winner
    int total = roll1 + roll2 + roll3;
    if (total >= 10 && total <= 18) {
        printf("You win!\n");
    } else {
        printf("You lose.\n");
    }

    return 0;
}