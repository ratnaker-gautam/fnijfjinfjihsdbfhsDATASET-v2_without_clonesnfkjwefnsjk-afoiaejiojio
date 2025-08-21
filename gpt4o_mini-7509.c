//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

// Function prototypes
void start();
void forest();
void cave();
void village();
void showInstructions();

int main() {
    printf("Welcome to the Adventure Game!\n");
    printf("Type 'instructions' to see how to play.\n");
    start();
    return 0;
}

void start() {
    char input[MAX_INPUT];

    while (1) {
        printf("You find yourself at the edge of a dark forest. What would you like to do? (explore/quit)\n");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        if (strcmp(input, "explore") == 0) {
            forest();
        } else if (strcmp(input, "quit") == 0) {
            printf("Thank you for playing!\n");
            exit(0);
        } else if (strcmp(input, "instructions") == 0) {
            showInstructions();
        } else {
            printf("Invalid command. Try again.\n");
        }
    }
}

void forest() {
    char input[MAX_INPUT];

    while (1) {
        printf("You are deep in the forest. You see a cave nearby and a path leading to a village. Where do you want to go? (cave/village/back)\n");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        if (strcmp(input, "cave") == 0) {
            cave();
        } else if (strcmp(input, "village") == 0) {
            village();
        } else if (strcmp(input, "back") == 0) {
            start();
        } else {
            printf("Invalid command. Try again.\n");
        }
    }
}

void cave() {
    char input[MAX_INPUT];

    while (1) {
        printf("You enter a dark, damp cave. You can hear dripping water echoing all around. What would you like to do? (explore/back)\n");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "explore") == 0) {
            printf("As you explore the cave, you stumble upon a treasure chest filled with gold!\n");
            printf("Congratulations! You've found the treasure! Type 'back' to return to the forest.\n");
        } else if (strcmp(input, "back") == 0) {
            forest();
        } else {
            printf("Invalid command. Try again.\n");
        }
    }
}

void village() {
    char input[MAX_INPUT];

    while (1) {
        printf("You arrive at a peaceful village. The villagers greet you warmly. What do you want to do? (talk/shop/back)\n");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "talk") == 0) {
            printf("You talk to the villagers and they offer you food and guidance for your journey.\n");
            printf("Type 'back' to return to the forest.\n");
        } else if (strcmp(input, "shop") == 0) {
            printf("You enter the shop and see various goods. You can buy 'food' or 'map'. Type 'back' to return to the village center.\n");
            fgets(input, MAX_INPUT, stdin);
            input[strcspn(input, "\n")] = 0;

            if (strcmp(input, "food") == 0) {
                printf("You bought some food. This will restore your energy for the journey!\n");
            } else if (strcmp(input, "map") == 0) {
                printf("You bought a map that shows various locations of interest!\n");
            } else if (strcmp(input, "back") == 0) {
                // Do nothing; back to village options
            } else {
                printf("Invalid command. Try again.\n");
            }
        } else if (strcmp(input, "back") == 0) {
            forest();
        } else {
            printf("Invalid command. Try again.\n");
        }
    }
}

void showInstructions() {
    printf("Instructions:\n");
    printf("1. Explore different locations by typing the available options (e.g., 'explore', 'cave', 'village').\n");
    printf("2. Type 'back' to return to the previous location.\n");
    printf("3. Type 'quit' at any point to exit the game.\n");
    printf("4. Good luck on your adventure!\n");
}