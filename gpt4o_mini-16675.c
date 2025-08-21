//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define ROOM_DESC_LENGTH 255

typedef struct Room {
    char description[ROOM_DESC_LENGTH];
    int hasGhost;
    struct Room* nextRoom;
} Room;

void createRooms(Room rooms[]);
void displayRoom(Room room);
int moveToNextRoom(Room* currentRoom);
void hauntedHouseSimulator();

int main() {
    srand(time(NULL));  // Seed for random number generation
    hauntedHouseSimulator();
    return 0;
}

void createRooms(Room rooms[]) {
    strcpy(rooms[0].description, "You stand in a dimly lit hallway. Shadows flicker in the corners.");
    rooms[0].hasGhost = rand() % 2; // Randomly assign a ghost
    rooms[0].nextRoom = &rooms[1];
    
    strcpy(rooms[1].description, "The atmosphere thickens. Something doesn't feel right.");
    rooms[1].hasGhost = rand() % 2;
    rooms[1].nextRoom = &rooms[2];

    strcpy(rooms[2].description, "A door creaks open by itself. You can hear whispers.");
    rooms[2].hasGhost = rand() % 2;
    rooms[2].nextRoom = &rooms[3];

    strcpy(rooms[3].description, "An inexplicable chill fills the air. Are you truly alone?");
    rooms[3].hasGhost = rand() % 2;
    rooms[3].nextRoom = &rooms[4];

    strcpy(rooms[4].description, "You found a hidden chamber. A dark shadow lurks behind you!");
    rooms[4].hasGhost = rand() % 2;
    rooms[4].nextRoom = NULL;  // End of rooms
}

void displayRoom(Room room) {
    printf("%s\n", room.description);
    if (room.hasGhost) {
        printf("A ghost appears before you! Panic sets in...\n");
    } else {
        printf("Just the echoes of your thoughts, maybe it's all in your head.\n");
    }
}

int moveToNextRoom(Room* currentRoom) {
    int choice;
    printf("Do you want to move to the next room? (1: Yes, 0: No): ");
    scanf("%d", &choice);
    return choice;
}

void hauntedHouseSimulator() {
    Room rooms[MAX_ROOMS];
    createRooms(rooms);
    
    Room* currentRoom = &rooms[0];

    while (currentRoom != NULL) {
        displayRoom(*currentRoom);
        
        if (currentRoom->hasGhost) {
            printf("You stumble back in terror! Must regain your composure...\n");
            printf("What if the ghost follows you? Should you stay still or escape? You have to decide quickly!\n");
        }

        if (!moveToNextRoom(currentRoom)) {
            printf("You stand frozen in fear, contemplating your next move in this dreadful house...\n");
            break;
        }

        currentRoom = currentRoom->nextRoom;
    }

    printf("You have exited the haunted house, but the memories may haunt you forever...\n");
}