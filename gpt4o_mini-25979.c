//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

typedef struct {
    char *description;
    int hasItem;
} Room;

typedef struct {
    char *name;
    char *dialogue;
} Character;

void showGreeting() {
    printf("Welcome to the Neon Abyss, a cyberpunk world of neon lights, rain-soaked streets,\n");
    printf("and corporate espionage. Will you uncover the mysteries hidden in the shadows?\n\n");
}

void showMenu() {
    printf("Choose your action:\n");
    printf("1. Explore the area\n");
    printf("2. Talk to a character\n");
    printf("3. Check Inventory\n");
    printf("4. Exit game\n");
}

void explore(Room *currentRoom) {
    printf("You look around: %s\n", currentRoom->description);
    if (currentRoom->hasItem) {
        printf("You found a cybernetic chip!\n");
        currentRoom->hasItem = 0; // Item collected
    }
}

void talk(Character *character) {
    printf("%s: %s\n", character->name, character->dialogue);
}

void checkInventory() {
    printf("You have a cybernetic chip in your inventory.\n");
}

int main() {
    char input[MAX_INPUT];
    int running = 1;
    Room alley = {"You are in a dark alley with flickering neon signs.", 1};
    Character hacker = {"Hacker", "I can give you information, but it will cost you."};
    
    showGreeting();

    while (running) {
        showMenu();
        fgets(input, MAX_INPUT, stdin);
        
        switch(input[0]) {
            case '1':
                explore(&alley);
                break;
            case '2':
                talk(&hacker);
                break;
            case '3':
                checkInventory();
                break;
            case '4':
                printf("Exiting the game. Stay safe in the neon shadows.\n");
                running = 0;
                break;
            default:
                printf("Invalid choice, try again.\n");
                break;
        }
    }
    
    return 0;
}