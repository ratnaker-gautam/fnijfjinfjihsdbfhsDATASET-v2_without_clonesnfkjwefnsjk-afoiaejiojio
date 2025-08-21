//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to print the haunted house
void printHauntedHouse() {
    printf("     /\n");
    printf("    /  \\\n");
    printf("   / \\  \\\n");
    printf("  / /\\ \\ \\\n");
    printf(" /_/ \\_\\_\n");
    printf("\n");
}

// Function to generate a random number between 1 and 6
int rollDice() {
    return rand() % 6 + 1;
}

// Function to move the player based on the roll of the dice
void movePlayer(int playerX, int playerY, int roll) {
    if(roll == 1) {
        if(playerY > 0) {
            playerY--;
        }
    } else if(roll == 2) {
        if(playerX < 4) {
            playerX++;
        }
    } else if(roll == 3) {
        if(playerX > 0) {
            playerX--;
        }
    } else if(roll == 4) {
        if(playerY < 4) {
            playerY++;
        }
    } else if(roll == 5) {
        if(playerX < 4) {
            playerX++;
        }
        if(playerY < 4) {
            playerY++;
        }
    } else if(roll == 6) {
        if(playerX > 0) {
            playerX--;
        }
        if(playerY < 4) {
            playerY++;
        }
    }
}

// Function to check if the player has reached the end of the haunted house
int checkWin(int playerX, int playerY) {
    if(playerX == 4 && playerY == 4) {
        return 1;
    }
    return 0;
}

// Main function
int main() {
    srand(time(0));
    int playerX = 0, playerY = 0;
    int gameWon = 0;

    while(!gameWon) {
        // Print the haunted house
        printHauntedHouse();

        // Print the player's current location
        printf("You are currently at (%d, %d)\n", playerX, playerY);

        // Roll the dice and move the player
        int roll = rollDice();
        movePlayer(playerX, playerY, roll);

        // Check if the player has won the game
        if(checkWin(playerX, playerY)) {
            printf("\nCongratulations! You have reached the end of the haunted house!\n");
            gameWon = 1;
        }
    }

    return 0;
}