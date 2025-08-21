//GPT-4o-mini DATASET v1.0 Category: Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define NUM_LOCATIONS 5
#define MAX_DESCRIPTION 256

typedef struct {
    char name[50];
    char description[MAX_DESCRIPTION];
    int id;
} Location;

void clearInputBuffer() {
    while (getchar() != '\n');
}

void displayHelp() {
    printf("Commands: \n");
    printf("  go <direction>: Move to a different location.\n");
    printf("  look: Look around the current location.\n");
    printf("  help: Display this help message.\n");
    printf("  quit: Exit the game.\n");
}

void printLocation(Location location) {
    printf("\nYou are at %s.\n", location.name);
    printf("%s\n", location.description);
    printf("\nWhat will you do? ");
}

int getLocationId(char *direction) {
    if (strcmp(direction, "north") == 0) return 1;
    if (strcmp(direction, "south") == 0) return 2;
    if (strcmp(direction, "east") == 0) return 3;
    if (strcmp(direction, "west") == 0) return 4;
    return -1; // Invalid direction
}

void gameLoop() {
    Location locations[NUM_LOCATIONS] = {
        {"The Cave", "A dark and damp cave with stalactites hanging from the ceiling.", 0},
        {"The Forest", "A lush green forest filled with the sounds of wildlife.", 1},
        {"The River", "A gentle river that flows through the landscape, glistening in the sunlight.", 2},
        {"The Mountain", "A towering mountain that reaches into the clouds.", 3},
        {"The Castle", "An ancient castle with crumbling walls and a mysterious aura.", 4}
    };
    
    int currentLocationId = 0;
    char input[MAX_INPUT];

    printf("Welcome to the Adventure Game!\n");
    displayHelp();
    
    while (1) {
        printLocation(locations[currentLocationId]);
        fgets(input, MAX_INPUT, stdin);
        
        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        if (strncmp(input, "go ", 3) == 0) {
            int newLocationId = getLocationId(input + 3);
            if (newLocationId >= 0 && newLocationId < NUM_LOCATIONS) {
                currentLocationId = newLocationId;
            } else {
                printf("You can't go that way!\n");
            }
        } else if (strcmp(input, "look") == 0) {
            printf("You take a moment to observe your surroundings...\n");
        } else if (strcmp(input, "help") == 0) {
            displayHelp();
        } else if (strcmp(input, "quit") == 0) {
            printf("Thanks for playing! Goodbye.\n");
            break;
        } else {
            printf("Unknown command. Type 'help' for a list of commands.\n");
        }
    }
}

int main() {
    // Start the game
    gameLoop();

    return 0;
}