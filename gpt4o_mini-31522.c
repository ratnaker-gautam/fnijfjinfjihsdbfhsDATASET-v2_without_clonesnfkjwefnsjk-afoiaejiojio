//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT 100
#define MAX_DESC 200

// Game States
typedef enum {
    START,
    FOREST,
    RIVER,
    CAVE,
    TREASURE,
    END
} GameState;

// Function Prototypes
void displayInstructions();
void startGame();
void forest();
void river();
void cave();
void treasure();

int main() {
    startGame();
    return 0;
}

void displayInstructions() {
    printf("Welcome to 'The Mystic Forest Adventure'!\n");
    printf("Your mission is to find the hidden treasure while avoiding dangers.\n");
    printf("You will be presented with choices to guide your journey.\n");
    printf("Type 'exit' to end the game at any point.\n");
    printf("Let's begin!\n");
}

void startGame() {
    char input[MAX_INPUT];
    GameState state = START;
    
    displayInstructions();

    while (state != END) {
        switch (state) {
            case START:
                printf("You find yourself at the edge of a dark, mysterious forest.\n");
                printf("Do you want to enter the forest? (yes/no): ");
                fgets(input, MAX_INPUT, stdin);
                if (strncmp(input, "yes", 3) == 0) {
                    state = FOREST;
                } else {
                    printf("You decide to turn back. Game Over!\n");
                    state = END;
                }
                break;

            case FOREST:
                forest();
                state = END; // Proceed to end game after leaving forest.
                break;
        }
    }
}

void forest() {
    char input[MAX_INPUT];
    printf("You are now in the forest. You can see paths leading to a river or a dark cave.\n");
    printf("Where would you like to go? (river/cave): ");
    fgets(input, MAX_INPUT, stdin);

    if (strncmp(input, "river", 5) == 0) {
        river();
    } else if (strncmp(input, "cave", 4) == 0) {
        cave();
    } else {
        printf("That's not a valid path. You are lost! Game Over!\n");
    }
}

void river() {
    char input[MAX_INPUT];
    printf("You arrive at the river. The water is rushing by swiftly.\n");
    printf("You can try to cross the river or return to the forest.\n");
    printf("What do you want to do? (cross/return): ");
    fgets(input, MAX_INPUT, stdin);

    if (strncmp(input, "cross", 5) == 0) {
        int success = rand() % 2; // 50% chance to successfully cross.
        if (success) {
            printf("You manage to cross the river safely!\n");
            treasure();
        } else {
            printf("You got swept away by the current! Game Over!\n");
        }
    } else if (strncmp(input, "return", 6) == 0) {
        forest();
    } else {
        printf("Invalid choice. You are lost! Game Over!\n");
    }
}

void cave() {
    char input[MAX_INPUT];
    printf("You enter the dark cave. It's damp and quiet.\n");
    printf("You hear strange noises coming from deeper inside the cave. Do you wish to explore or leave? (explore/leave): ");
    fgets(input, MAX_INPUT, stdin);

    if (strncmp(input, "explore", 7) == 0) {
        printf("You bravely venture deeper into the cave.\n");
        int danger = rand() % 2; // 50% chance of encountering danger.
        if (danger) {
            printf("A wild beast appears! You quickly run back to the entrance. Game Over!\n");
        } else {
            printf("Lucky for you, there is a hidden treasure chest here!\n");
            treasure();
        }
    } else if (strncmp(input, "leave", 5) == 0) {
        forest();
    } else {
        printf("That's not an option. You are lost! Game Over!\n");
    }
}

void treasure() {
    printf("You've found the treasure! Congratulations, you win!\n");
    printf("You can now enjoy your riches!\n");
    printf("Thank you for playing 'The Mystic Forest Adventure'!\n");
}