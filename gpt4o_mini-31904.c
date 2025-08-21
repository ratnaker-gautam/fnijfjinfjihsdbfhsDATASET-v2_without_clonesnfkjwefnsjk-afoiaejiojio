//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

void displayInstructions() {
    printf("Welcome to the Mystical Forest Adventure!\n");
    printf("You can explore different paths, encounter creatures, and find treasures.\n");
    printf("Type 'exit' to quit the game at any time.\n");
}

void clearInputBuffer() {
    while(getchar() != '\n');
}

void getInput(char *input) {
    fgets(input, MAX_INPUT, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character
}

void exploreForest() {
    char choice[MAX_INPUT];
    printf("You are in a dark forest. Paths lead to the north, east, and west.\n");
    printf("Which path do you want to take? (north/east/west)\n");

    while(1) {
        getInput(choice);
        
        if (strcmp(choice, "north") == 0) {
            printf("You encounter a wise old owl who gives you advice on your journey.\n");
            break;
        } else if (strcmp(choice, "east") == 0) {
            printf("You meet a friendly deer who guides you to a hidden treasure!\n");
            break;
        } else if (strcmp(choice, "west") == 0) {
            printf("You stumble upon a mischievous goblin who challenges you to a riddle.\n");
            break;
        } else if (strcmp(choice, "exit") == 0) {
            printf("Thank you for playing! Goodbye!\n");
            exit(0);
        } else {
            printf("Invalid choice! Please choose north, east, or west.\n");
        }
    }
}

void playGame() {
    char input[MAX_INPUT];

    displayInstructions();

    while(1) {
        printf("What do you want to do? (explore/quit)\n");
        getInput(input);

        if (strcmp(input, "explore") == 0) {
            exploreForest();
        } else if (strcmp(input, "quit") == 0) {
            printf("Exiting the game. Thank you for playing!\n");
            exit(0);
        } else if (strcmp(input, "exit") == 0) {
            printf("Exiting the game. Thank you for playing!\n");
            exit(0);
        } else {
            printf("Invalid command. Please type 'explore' to go on an adventure or 'quit' to exit.\n");
        }
    }
}

int main() {
    playGame();
    return 0;
}