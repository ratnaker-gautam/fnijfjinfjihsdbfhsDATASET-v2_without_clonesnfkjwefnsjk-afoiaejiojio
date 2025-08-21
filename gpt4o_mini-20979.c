//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_DESC 100

typedef struct {
    char name[20];
    char description[MAX_DESC];
} Room;

Room rooms[MAX_ROOMS];
int currentRoom = 0;

void initializeRooms() {
    strcpy(rooms[0].name, "Entrance");
    strcpy(rooms[0].description, "You stand at the entrance of the haunted house. An eerie atmosphere surrounds you.");

    strcpy(rooms[1].name, "Living Room");
    strcpy(rooms[1].description, "A dusty living room. Cobwebs hang from the corners, and an old portrait watches you.");

    strcpy(rooms[2].name, "Kitchen");
    strcpy(rooms[2].description, "The kitchen is dark and cold. You hear the sound of dripping water echoing.");

    strcpy(rooms[3].name, "Cellar");
    strcpy(rooms[3].description, "The cellar is filled with old barrels and a deep, unsettling silence.");

    strcpy(rooms[4].name, "Attic");
    strcpy(rooms[4].description, "The attic is cramped and filled with forgotten memories. A ghostly figure flickers in the corner.");
}

void displayCurrentRoom() {
    printf("\nYou are in the %s.\n", rooms[currentRoom].name);
    printf("%s\n", rooms[currentRoom].description);
    
    if (currentRoom == 0) {
        printf("You can go to the Living Room.\n");
    } else if (currentRoom == 1) {
        printf("You can go back to the Entrance or to the Kitchen.\n");
    } else if (currentRoom == 2) {
        printf("You can go back to the Living Room or down to the Cellar.\n");
    } else if (currentRoom == 3) {
        printf("You can go back to the Kitchen or up to the Attic.\n");
    } else if (currentRoom == 4) {
        printf("You can go back down to the Cellar.\n");
    }
}

int getRandomEvent() {
    return rand() % 3; // Random event: return 0, 1, or 2.
}

void encounterEvent() {
    int event = getRandomEvent();
    switch (event) {
        case 0:
            printf("A ghost appears and scares you!\n");
            break;
        case 1:
            printf("You find an old diary filled with eerie writings.\n");
            break;
        case 2:
            printf("Suddenly, the lights flicker ominously around you.\n");
            break;
    }
}

void moveToRoom(char *direction) {
    if (strcmp(direction, "Living Room") == 0 && currentRoom == 0) {
        currentRoom = 1;
    } else if (strcmp(direction, "Entrance") == 0 && currentRoom == 1) {
        currentRoom = 0;
    } else if (strcmp(direction, "Kitchen") == 0 && currentRoom == 1) {
        currentRoom = 2;
    } else if (strcmp(direction, "Cellar") == 0 && currentRoom == 2) {
        currentRoom = 3;
    } else if (strcmp(direction, "Attic") == 0 && currentRoom == 3) {
        currentRoom = 4;
    } else if (strcmp(direction, "Cellar") == 0 && currentRoom == 4) {
        currentRoom = 3;
    } else {
        printf("You can't go that way!\n");
        return;
    }
    encounterEvent();
}

int main() {
    char command[50];
    srand(time(NULL));
    initializeRooms();

    printf("Welcome to the Haunted House Simulator!\n");
    while (1) {
        displayCurrentRoom();
        printf("What will you do? (Type room name to move or 'quit' to exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "quit") == 0) {
            printf("You have exited the haunted house. Goodbye!\n");
            break;
        }

        moveToRoom(command);
    }
    
    return 0;
}