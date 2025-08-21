//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define NUM_ROOMS 5

typedef struct Room {
    char description[256];
    char items[256];
    int connectedRooms[4]; // Up, Down, Left, Right connections
} Room;

Room rooms[NUM_ROOMS];

void setupRooms() {
    // Room descriptions and items
    strcpy(rooms[0].description, "You are in a dark cave. A faint light flickers in the distance.");
    strcpy(rooms[0].items, "a rusty sword");

    strcpy(rooms[1].description, "You find yourself in an ancient forest. The trees loom tall and thick.");
    strcpy(rooms[1].items, "a healing herb");

    strcpy(rooms[2].description, "You are in a majestic castle. Tattered banners hang from the stone walls.");
    strcpy(rooms[2].items, "a dusty spellbook");

    strcpy(rooms[3].description, "You are standing at the edge of a raging river. The water flows swiftly.");
    strcpy(rooms[3].items, "a small boat");

    strcpy(rooms[4].description, "You stand on a high mountain peak. The view is breathtaking.");
    strcpy(rooms[4].items, "an enchanted gemstone");

    // Room connections
    rooms[0].connectedRooms[0] = 1; // Up
    rooms[0].connectedRooms[1] = -1; // Down
    rooms[0].connectedRooms[2] = -1; // Left
    rooms[0].connectedRooms[3] = -1; // Right

    rooms[1].connectedRooms[0] = 2; // Up
    rooms[1].connectedRooms[1] = 0; // Down
    rooms[1].connectedRooms[2] = -1; // Left
    rooms[1].connectedRooms[3] = -1; // Right

    rooms[2].connectedRooms[0] = -1; // Up
    rooms[2].connectedRooms[1] = 1; // Down
    rooms[2].connectedRooms[2] = -1; // Left
    rooms[2].connectedRooms[3] = 3; // Right

    rooms[3].connectedRooms[0] = -1; // Up
    rooms[3].connectedRooms[1] = -1; // Down
    rooms[3].connectedRooms[2] = 2; // Left
    rooms[3].connectedRooms[3] = 4; // Right

    rooms[4].connectedRooms[0] = -1; // Up
    rooms[4].connectedRooms[1] = 3; // Down
    rooms[4].connectedRooms[2] = -1; // Left
    rooms[4].connectedRooms[3] = -1; // Right
}

void printRoom(int roomIndex) {
    printf("%s\n", rooms[roomIndex].description);
    printf("You see %s here.\n", rooms[roomIndex].items);
}
  
void takeInput(char *buffer) {
    printf("> ");
    fgets(buffer, MAX_INPUT, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Removing the newline character
}

void playerTurn(int *currentRoom) {
    char input[MAX_INPUT];

    while (1) {
        printRoom(*currentRoom);
        takeInput(input);
        
        if (strcmp(input, "look") == 0) {
            printRoom(*currentRoom);
        } else if (strcmp(input, "up") == 0 && rooms[*currentRoom].connectedRooms[0] != -1) {
            *currentRoom = rooms[*currentRoom].connectedRooms[0];
        } else if (strcmp(input, "down") == 0 && rooms[*currentRoom].connectedRooms[1] != -1) {
            *currentRoom = rooms[*currentRoom].connectedRooms[1];
        } else if (strcmp(input, "left") == 0 && rooms[*currentRoom].connectedRooms[2] != -1) {
            *currentRoom = rooms[*currentRoom].connectedRooms[2];
        } else if (strcmp(input, "right") == 0 && rooms[*currentRoom].connectedRooms[3] != -1) {
            *currentRoom = rooms[*currentRoom].connectedRooms[3];
        } else if (strcmp(input, "quit") == 0) {
            printf("Thanks for playing!\n");
            exit(0);
        } else {
            printf("Invalid command!\n");
        }
    }
}

int main() {
    int currentRoom = 0; // Start at the first room

    setupRooms();
    printf("Welcome to the Adventure Game!\n");
    printf("Explore the rooms, collect items, and find your way!\n\n");

    playerTurn(&currentRoom);
  
    return 0;
}