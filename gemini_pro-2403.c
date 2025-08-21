//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A magical hat that can conjure up random numbers
int roll_the_hat(int sides) {
    // Seed the random number generator with the current time
    srand(time(NULL));

    // Roll the hat and return a random number between 1 and the number of sides
    return rand() % sides + 1;
}

// A valiant knight embarking on a quest to conquer a treacherous dungeon
void conquer_the_dungeon() {
    // The knight's trusty dice, ready to guide him through the dungeon's perils
    int dice[6] = {1, 2, 3, 4, 5, 6};

    // The dungeon's treacherous obstacles, each requiring a different dice roll to overcome
    int obstacles[5] = {2, 4, 6, 8, 10};

    // The knight's quest begins!
    for (int i = 0; i < 5; i++) {
        // Roll the dice to overcome the current obstacle
        int roll = roll_the_hat(6);

        // Did the knight succeed in overcoming the obstacle?
        if (roll >= obstacles[i]) {
            printf("The valiant knight conquers the treacherous obstacle!\n");
        } else {
            printf("Alas, the valiant knight falls to the treacherous obstacle!\n");
            return;
        }
    }

    // The knight has conquered the dungeon!
    printf("Hurrah! The valiant knight has conquered the treacherous dungeon!\n");
}

// The main function, where the knight's epic journey begins
int main() {
    // Welcome the knight to their adventure
    printf("Welcome, valiant knight, to the treacherous dungeon!\n");

    // Let the knight conquer the dungeon with the power of dice
    conquer_the_dungeon();

    // Bid farewell to the valiant knight
    printf("Farewell, valiant knight, may your adventures be forever etched in legend!\n");

    return 0;
}