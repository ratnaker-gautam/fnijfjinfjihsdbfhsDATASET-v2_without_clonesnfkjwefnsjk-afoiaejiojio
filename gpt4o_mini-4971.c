//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT 100

void clearScreen() {
    printf("\033[H\033[J");
}

void printWelcome() {
    clearScreen();
    printf("========================================\n");
    printf("     WELCOME TO THE MYSTERIOUS CAVERN!  \n");
    printf("========================================\n");
    printf("You are an adventurous explorer embarking on a thrilling quest.\n");
    printf("Your mission is to find the hidden treasure deep within the cavern.\n");
    printf("Choose your path wisely and survive the perils that lie ahead!\n\n");
}

void printInstructions() {
    printf("Instructions:\n");
    printf("1. Enter commands to navigate the cavern.\n");
    printf("2. You can type 'look', 'go [direction]', 'take [item]', or 'quit'.\n");
    printf("3. Explore and enjoy the adventure!\n\n");
}

void getInput(char *input) {
    printf("> ");
    fgets(input, MAX_INPUT, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character
}

void encounterMonster() {
    printf("Oh no! A wild monster appears!\n");
    printf("What will you do? (run/fight)\n");
}

void displayGoodbye() {
    printf("Thank you for playing! May your next adventure be just as thrilling!\n");
}

int main() {
    char input[MAX_INPUT];

    printWelcome();
    printInstructions();

    while (1) {
        getInput(input);

        if (strcmp(input, "quit") == 0) {
            displayGoodbye();
            break;
        } else if (strcmp(input, "look") == 0) {
            printf("You find yourself in a dimly lit cavern. There are paths to your left and right.\n");
        } else if (strcmp(input, "go left") == 0) {
            printf("You venture left into the darkness. Suddenly...\n");
            encounterMonster();
            getInput(input);
            if (strcmp(input, "run") == 0) {
                printf("You managed to escape the monster! Phew!\n");
            } else if (strcmp(input, "fight") == 0) {
                printf("The monster attacks you! You bravely fight back but...\n");
                printf("You fell slain! Game over.\n");
                break;
            } else {
                printf("Not a valid action! You should either run or fight!\n");
            }
        } else if (strcmp(input, "go right") == 0) {
            printf("You walk right; the air feels different. You see a shiny object...\n");
            printf("It's a treasure chest! Do you want to open it? (yes/no)\n");
            getInput(input);
            if (strcmp(input, "yes") == 0) {
                printf("Congratulations! You found the treasure: A Golden Crown!\n");
                printf("You are now the richest adventurer in the land!\n");
                break;
            } else {
                printf("You decide to leave the treasure untouched. Brave yet cautious!\n");
            }
        } else {
            printf("Invalid command! Try 'look', 'go left', 'go right', or 'quit'.\n");
        }
    }

    return 0;
}