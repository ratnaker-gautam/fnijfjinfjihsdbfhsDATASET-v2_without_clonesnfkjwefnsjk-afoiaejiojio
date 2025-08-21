//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define ROOM_COUNT 5

typedef struct Room {
    char *description;
    char *items;
    struct Room *north;
    struct Room *south;
    struct Room *east;
    struct Room *west;
} Room;

Room *createRoom(char *description, char *items) {
    Room *newRoom = (Room *)malloc(sizeof(Room));
    newRoom->description = description;
    newRoom->items = items;
    newRoom->north = NULL;
    newRoom->south = NULL;
    newRoom->east = NULL;
    newRoom->west = NULL;
    return newRoom;
}

void setupRooms(Room *rooms[]) {
    rooms[0] = createRoom("You are in a dimly lit cave. The smell of damp earth fills the air.", "a rusty key");
    rooms[1] = createRoom("You are in a vast hall with shiny marble floors. A grand chandelier hangs from the ceiling.", "a golden goblet");
    rooms[2] = createRoom("You find yourself in a dusty library. Shelves are filled with ancient books.", "an old tome");
    rooms[3] = createRoom("You are in a dark forest. The trees loom overhead, and the ground is covered in leaves.", "a mystical herb");
    rooms[4] = createRoom("You are in an abandoned castle. Broken furniture and cobwebs surround you.", "a treasure map");

    rooms[0]->south = rooms[1];
    rooms[0]->east = rooms[2];
    rooms[1]->north = rooms[0];
    rooms[1]->south = rooms[3];
    rooms[2]->west = rooms[0];
    rooms[2]->south = rooms[4];
    rooms[3]->north = rooms[1];
    rooms[4]->north = rooms[2];
}

void freeRooms(Room *rooms[]) {
    for (int i = 0; i < ROOM_COUNT; i++) {
        free(rooms[i]);
    }
}

void printRoomInfo(Room *currentRoom) {
    printf("\n%s\n", currentRoom->description);
    printf("You see: %s\n", currentRoom->items);
    printf("Exits: ");
    
    if (currentRoom->north) printf("North ");
    if (currentRoom->south) printf("South ");
    if (currentRoom->east) printf("East ");
    if (currentRoom->west) printf("West ");
    
    printf("\n");
}

Room *move(Room *currentRoom, const char *direction) {
    if (strcmp(direction, "north") == 0) {
        return currentRoom->north ? currentRoom->north : currentRoom;
    } else if (strcmp(direction, "south") == 0) {
        return currentRoom->south ? currentRoom->south : currentRoom;
    } else if (strcmp(direction, "east") == 0) {
        return currentRoom->east ? currentRoom->east : currentRoom;
    } else if (strcmp(direction, "west") == 0) {
        return currentRoom->west ? currentRoom->west : currentRoom;
    }
    return currentRoom; // Stay in the same room if invalid direction
}

int main() {
    Room *rooms[ROOM_COUNT];
    setupRooms(rooms);
    
    Room *currentRoom = rooms[0];
    char input[MAX_INPUT];
    
    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("Type 'help' for a list of commands.\n");

    while (1) {
        printRoomInfo(currentRoom);
        
        printf("What do you want to do? ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character
        
        if (strcmp(input, "quit") == 0) {
            printf("Thanks for playing!\n");
            break;
        } else if (strcmp(input, "help") == 0) {
            printf("Commands: north, south, east, west, quit\n");
        } else {
            currentRoom = move(currentRoom, input);
            if (currentRoom == rooms[0]) {
                printf("You can't go that way!\n");
            }
        }
    }
    
    freeRooms(rooms);
    return 0;
}