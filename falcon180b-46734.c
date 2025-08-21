//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: peaceful
#include <stdio.h>

// Function to print a message with a delay
void printMessage(char* message) {
    for (int i = 0; message[i]!= '\0'; i++) {
        printf("%c", message[i]);
        fflush(stdout);
        usleep(100000);
    }
}

int main() {
    // Initialize variables
    int playerX = 0;
    int playerY = 0;
    int treasureX = 10;
    int treasureY = 10;
    int gameWon = 0;

    // Print introduction
    printMessage("Welcome to the peaceful adventure game!\n\n");
    printMessage("You are in a serene forest, surrounded by tall trees and gentle streams.\n");
    printMessage("Your goal is to find the hidden treasure, which is said to bring eternal peace and happiness.\n");
    printMessage("Use the arrow keys to move around. Press 'q' to quit.\n\n");

    // Main game loop
    while (gameWon == 0) {
        // Print current location
        printf("You are currently at (%d, %d)\n", playerX, playerY);

        // Get player input
        char input = getchar();

        // Move player based on input
        switch (input) {
            case 'w':
                if (playerY > 0 && (playerX == treasureX && playerY == treasureY)) {
                    gameWon = 1;
                } else if (playerY > 0) {
                    playerY--;
                }
                break;
            case's':
                if (playerY < 10 && (playerX == treasureX && playerY == treasureY)) {
                    gameWon = 1;
                } else if (playerY < 10) {
                    playerY++;
                }
                break;
            case 'a':
                if (playerX > 0 && (playerY == treasureX && playerX == treasureY)) {
                    gameWon = 1;
                } else if (playerX > 0) {
                    playerX--;
                }
                break;
            case 'd':
                if (playerX < 10 && (playerY == treasureX && playerX == treasureY)) {
                    gameWon = 1;
                } else if (playerX < 10) {
                    playerX++;
                }
                break;
            case 'q':
                gameWon = 1;
                break;
            default:
                printf("Invalid input. Please try again.\n");
        }

        // Check if game has been won
        if (gameWon == 1) {
            printMessage("Congratulations! You have found the hidden treasure and achieved eternal peace and happiness.\n");
        }
    }

    return 0;
}