//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function prototypes
void adventure_start();
void adventure_move();
void adventure_fight();
void adventure_end();

int main() {
    // Start the adventure game
    adventure_start();

    // Loop until the user wants to quit
    while (true) {
        // Get user input
        char choice;
        scanf("Enter your choice (q to quit, m to move, f to fight): ");
        choice = getchar();
        choice = toupper(choice);

        // Process user input
        if (choice == 'Q') {
            adventure_end();
            break;
        } else if (choice == 'M') {
            adventure_move();
        } else if (choice == 'F') {
            adventure_fight();
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

void adventure_start() {
    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("You find yourself in a dark forest. What do you do?\n");
    printf("1. Go left\n");
    printf("2. Go right\n");
    printf("3. Stay put\n");
    printf("Enter your choice: ");
}

void adventure_move() {
    printf("You move forward and come across a river. What do you do?\n");
    printf("1. Cross the river\n");
    printf("2. Go back\n");
    printf("Enter your choice: ");
}

void adventure_fight() {
    printf("You come face to face with a bear. What do you do?\n");
    printf("1. Run away\n");
    printf("2. Fight the bear\n");
    printf("Enter your choice: ");
}

void adventure_end() {
    printf("Game over. Thanks for playing!\n");
}