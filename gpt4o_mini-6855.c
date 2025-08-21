//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 5
#define MAX_ITEMS 3
#define MAX_GHOSTS 3

typedef struct {
    char *name;
    int ghostChance;
} Room;

typedef struct {
    char *itemName;
} Item;

Room rooms[NUM_ROOMS] = {
    {"Entrance Hall", 30},
    {"Library", 50},
    {"Dining Room", 20},
    {"Cellar", 70},
    {"Attic", 40}
};

Item items[MAX_ITEMS] = {
    {"Candle"},
    {"Old Key"},
    {"Mysterious Map"}
};

void printRoom(int currentRoom) {
    printf("You are in the %s.\n", rooms[currentRoom].name);
}

int encounterGhost(int chance) {
    int r = rand() % 100;
    return r < chance;  // Returns true if ghost appears
}

void itemFound() {
    int index = rand() % MAX_ITEMS;
    printf("You found a %s!\n", items[index].itemName);
}

void randomEvent() {
    int r = rand() % 100;
    if (r < 20) {
        itemFound();
    } else if (r < 50) {
        printf("You hear strange noises echoing in the distance.\n");
    } else {
        printf("Nothing happens...\n");
    }
}

void playGame() {
    int currentRoom = 0;
    char choice;
    
    printf("Welcome to the Haunted House Simulator!\n");
    printf("Can you survive the horrors within?\n");

    while (1) {
        printRoom(currentRoom);
        
        // Check for ghost encounter
        if (encounterGhost(rooms[currentRoom].ghostChance)) {
            printf("A ghost appears! You have to escape!\n");
            printf("Press 'e' to escape or 'f' to fight back:\n");
            choice = getchar();
            getchar(); // Consume newline character

            if (choice == 'e') {
                printf("You managed to escape!\n");
            } else if (choice == 'f') {
                printf("You fought bravely, but the ghost overpowers you!\n");
                break;  // Player loses
            } else {
                printf("Invalid choice! The ghost catches you!\n");
                break;  // Player loses
            }
        } else {
            randomEvent();
        }

        // Room navigation options
        printf("Choose your next move (n = next room, q = quit): ");
        choice = getchar();
        getchar(); // Consume newline character

        if (choice == 'n') {
            currentRoom = (currentRoom + 1) % NUM_ROOMS;
        } else if (choice == 'q') {
            printf("You chose to leave the haunted house. Game over!\n");
            break; // Player quits
        } else {
            printf("Invalid choice! Choose either 'n' or 'q'.\n");
        }
    }
}

int main() {
    srand(time(NULL));  // Seed for random number generation
    playGame();
    return 0;
}