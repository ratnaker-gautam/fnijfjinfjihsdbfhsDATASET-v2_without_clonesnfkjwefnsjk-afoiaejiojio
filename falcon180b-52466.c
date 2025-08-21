//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Define the number of stars in the universe
    const int NUM_STARS = 1000000;

    // Define the size of each star
    const int STAR_SIZE = 1;

    // Define the maximum distance between stars
    const int MAX_DISTANCE = 10000;

    // Define the player's starting position
    int playerX = 0;
    int playerY = 0;

    // Initialize the game board with stars
    int stars[NUM_STARS];
    for (int i = 0; i < NUM_STARS; i++) {
        stars[i] = rand() % (MAX_DISTANCE * 2) - MAX_DISTANCE;
    }

    // Print the initial game board
    printf("Welcome to the Universe!\n");
    printf("You are currently located at (%d, %d)\n", playerX, playerY);
    printf("There are %d stars in the universe.\n", NUM_STARS);
    printf("Their positions are:\n");
    for (int i = 0; i < NUM_STARS; i++) {
        printf("%d ", stars[i]);
    }
    printf("\n");

    // Main game loop
    while (1) {

        // Get player input
        char input[10];
        printf("Enter your move (up, down, left, right): ");
        scanf("%s", input);

        // Update player position based on input
        switch (input[0]) {
            case 'u':
                playerY -= STAR_SIZE;
                break;
            case 'd':
                playerY += STAR_SIZE;
                break;
            case 'l':
                playerX -= STAR_SIZE;
                break;
            case 'r':
                playerX += STAR_SIZE;
                break;
            default:
                printf("Invalid input.\n");
        }

        // Check if player has collided with a star
        int starIndex = rand() % NUM_STARS;
        if (stars[starIndex] == playerX && stars[starIndex] == playerY) {
            printf("Congratulations! You have discovered a star!\n");
        } else {
            printf("You have not discovered a star.\n");
        }

        // Print the updated game board
        printf("You are currently located at (%d, %d)\n", playerX, playerY);
        printf("The stars are still in the same positions:\n");
        for (int i = 0; i < NUM_STARS; i++) {
            printf("%d ", stars[i]);
        }
        printf("\n");

        // Check if player wants to quit
        char quitInput[10];
        printf("Press Q to quit or any other key to continue: ");
        scanf("%s", quitInput);
        if (quitInput[0] == 'Q' || quitInput[0] == 'q') {
            break;
        }
    }

    // Print farewell message
    printf("Thank you for playing!\n");

    return 0;
}