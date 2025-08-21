//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

// Function to roll a dice of n sides
int roll_dice(int n) {
    return rand() % n + 1;
}

// Function to simulate rolling two dice and returning the sum
int roll_two_dice() {
    return roll_dice(6) + roll_dice(6);
}

// Function to play a game of craps
void play_craps() {
    int point;  // The point number
    int roll;   // The current roll

    // Roll the dice to establish the point
    roll = roll_two_dice();
    if (roll == 7 || roll == 11) {
        printf("Player wins!\n");
    } else if (roll == 2 || roll == 3 || roll == 12) {
        printf("Player loses!\n");
    } else {
        point = roll;
        printf("Point established: %d\n", point);

        // Keep rolling until the player wins or loses
        while (1) {
            roll = roll_two_dice();
            if (roll == point) {
                printf("Player wins!\n");
                break;
            } else if (roll == 7) {
                printf("Player loses!\n");
                break;
            }
        }
    }
}

int main() {
    // Set the random seed
    srand(time(NULL));

    // Play a game of craps
    play_craps();

    return 0;
}