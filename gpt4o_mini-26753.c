//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

void clearScreen() {
    printf("\e[1;1H\e[2J");
}

void printIntro() {
    printf("Welcome to the Dungeon of Doom!\n");
    printf("You find yourself in a dark cavern. Your quest is to find the hidden treasure.\n");
    printf("You'll encounter creatures and other dangers along the way.\n");
    printf("Type 'help' for available commands.\n");
}

void printHelp() {
    printf("Available commands:\n");
    printf("  go [direction] - Move in the specified direction (north, south, east, west)\n");
    printf("  look - Look around to see your environment.\n");
    printf("  inventory - Check what items you have.\n");
    printf("  take [item] - Pick up an item you find.\n");
    printf("  use [item] - Use an item from your inventory.\n");
    printf("  exit - Quit the game.\n");
}

void printStatus() {
    printf("You have:\n");
    printf("  - A rusty sword \n");
    printf("  - A health potion\n");
}

int main() {
    char command[MAX_LENGTH];
    int gameOver = 0;

    clearScreen();
    printIntro();

    while (!gameOver) {
        printf("> ");
        fgets(command, MAX_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "help") == 0) {
            printHelp();
        } else if (strcmp(command, "look") == 0) {
            printf("You are in a dark room with two doors. One leads north, and the other leads east.\n");
        } else if (strcmp(command, "inventory") == 0) {
            printStatus();
        } else if (strcmp(command, "go north") == 0) {
            printf("You go north and encounter a fierce goblin!\n");
            printf("You can try to fight or run away!\n");
        } else if (strcmp(command, "go east") == 0) {
            printf("You open the door and find a pile of treasure!\n");
            printf("Congratulations, you have completed your quest!\n");
            gameOver = 1; // Set gameOver flag to end game
        } else if (strcmp(command, "take treasure") == 0) {
            printf("You can't take the treasure now, you need to open the door first!\n");
        } else if (strcmp(command, "use health potion") == 0) {
            printf("You drink the health potion and feel rejuvenated!\n");
            printf("Your health is now full!\n");
        } else if (strcmp(command, "exit") == 0) {
            printf("Thank you for playing! See you next time!\n");
            gameOver = 1; // Exit the game loop
        } else {
            printf("Unknown command. Type 'help' for assistance.\n");
        }
    }

    return 0;
}