//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number
int randomNumber(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

int main() {
    srand(time(0)); // Seed the random number generator with current time

    // Variables to keep track of player's health and score
    int health = 100;
    int score = 0;

    printf("Welcome to the Haunted House Simulator!\n");
    printf("Your health is %d.\n", health);
    printf("Your score is %d.\n", score);

    // Loop until the player dies or wins
    while (health > 0 && score < 100) {
        // Generate a random number to decide what happens
        int event = randomNumber(1, 4);

        // If the player encounters a ghost, they lose health
        if (event == 1) {
            health -= 10;
            printf("You encountered a ghost! Your health is now %d.\n", health);
        }
        // If the player finds a key, they gain score
        else if (event == 2) {
            score += 10;
            printf("You found a key! Your score is now %d.\n", score);
        }
        // If the player finds a treasure chest, they gain score and health
        else if (event == 3) {
            score += 20;
            health += 20;
            printf("You found a treasure chest! Your score is now %d and your health is now %d.\n", score, health);
        }
        // If the player encounters a monster, they lose health
        else if (event == 4) {
            health -= 20;
            printf("You encountered a monster! Your health is now %d.\n", health);
        }
    }

    // If the player wins, they get a congratulatory message
    if (health > 0 && score >= 100) {
        printf("Congratulations! You survived and found all the treasure!\n");
    }

    // If the player loses, they get a game over message
    else {
        printf("Game Over!\n");
    }

    return 0;
}