//LLAMA2-13B DATASET v1.0 Category: Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Global variables
const int MAGIC_NUMBER = 42;
const char* WORD_LIST[] = {"apple", "banana", "cherry", "date", "elephant"};
const int WORD_LIST_SIZE = sizeof(WORD_LIST) / sizeof(WORD_LIST[0]);

// Function declarations
void print_shocked(const char* message);
int roll_dice(int num_dice, int sides);

int main() {
    // Initialize game state
    int score = 0;
    int turn = 0;

    // Print initial game state
    print_shocked("Welcome to the Shocked Game!");

    // Main game loop
    while (1) {
        // Roll dice
        int roll = roll_dice(2, 6);

        // Update game state
        if (roll == 1) {
            // Player gets a surprise!
            print_shocked("Oh my gosh, you got a surprise!");
            turn++;
        } else if (roll == 2) {
            // Player gets a bonus!
            print_shocked("Wow, you got a bonus!");
            score += 10;
        } else {
            // Player loses a turn
            print_shocked("Oops, you lost a turn!");
            turn--;
        }

        // Check for game over
        if (turn < 0) {
            print_shocked("Game over, better luck next time!");
            break;
        }
    }

    // Print final game state
    print_shocked("Final score: ");
    printf("%d\n", score);

    return 0;
}

// Functions
void print_shocked(const char* message) {
    printf("😱 %s\n", message);
}

int roll_dice(int num_dice, int sides) {
    int roll = 0;
    for (int i = 0; i < num_dice; i++) {
        roll += (rand() % sides) + 1;
    }
    return roll;
}