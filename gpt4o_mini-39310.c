//GPT-4o-mini DATASET v1.0 Category: Game ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 50
#define MAX_ROOM 10

typedef struct {
    char name[MAX_LENGTH];
    int monster; // 1 if there's a monster, 0 otherwise
    int treasure; // 1 if there's a treasure, 0 otherwise
    int key; // 1 if there's a key, 0 otherwise
} Room;

void initializeRooms(Room rooms[]) {
    for (int i = 0; i < MAX_ROOM; i++) {
        snprintf(rooms[i].name, MAX_LENGTH, "Room %d", i + 1);
        rooms[i].monster = rand() % 2; // Randomly assign monster
        rooms[i].treasure = rand() % 2; // Randomly assign treasure
        rooms[i].key = rand() % 2; // Randomly assign key
    }
}

void displayRoom(const Room *room) {
    printf("You are in %s.\n", room->name);
    if (room->monster) {
        printf("Beware! There is a monster here!\n");
    }
    if (room->treasure) {
        printf("You found some treasure!\n");
    }
    if (room->key) {
        printf("You found a key!\n");
    }
}

int getValidInput() {
    int choice;
    while (1) {
        char buffer[MAX_LENGTH];
        printf("Choose a room (1 - %d) or (0) to exit: ", MAX_ROOM);
        fgets(buffer, sizeof(buffer), stdin);
        if (sscanf(buffer, "%d", &choice) == 1 && choice >= 0 && choice <= MAX_ROOM) {
            break;
        } else {
            printf("Invalid input. Please enter a number between 0 and %d.\n", MAX_ROOM);
        }
    }
    return choice;
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    Room rooms[MAX_ROOM];
    initializeRooms(rooms);

    printf("Welcome to the Dungeon Adventure Game!\n");

    while (1) {
        int choice = getValidInput();

        if (choice == 0) {
            printf("Thanks for playing!\n");
            break;
        }
        
        Room currentRoom = rooms[choice - 1];
        displayRoom(&currentRoom);

        if (currentRoom.monster) {
            printf("You have been defeated by the monster. Game Over!\n");
            break;
        } else {
            printf("You explore further...\n");
        }
    }

    return 0;
}