//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define ROOM_NAME_LENGTH 50

typedef struct {
    char name[ROOM_NAME_LENGTH];
    char description[256];
    int hasMonster;
} Room;

void initializeRooms(Room* rooms) {
    // Initialize rooms with names and descriptions
    strcpy(rooms[0].name, "Entrance Hall");
    strcpy(rooms[0].description, "A dark and dusty hall filled with cobwebs.");
    rooms[0].hasMonster = 0;

    strcpy(rooms[1].name, "Library");
    strcpy(rooms[1].description, "A room stacked with ancient, decaying books. The sound of pages rustling echoes.");
    rooms[1].hasMonster = 1;

    strcpy(rooms[2].name, "Dining Room");
    strcpy(rooms[2].description, "A grand table set for a feast that never was. Shadows flicker from the corner.");
    rooms[2].hasMonster = 1;

    strcpy(rooms[3].name, "Conservatory");
    strcpy(rooms[3].description, "A glass room filled with dead plants, fog creeping along the floor.");
    rooms[3].hasMonster = 0;

    strcpy(rooms[4].name, "Attic");
    strcpy(rooms[4].description, "An old attic filled with dusty furniture and forgotten memories.");
    rooms[4].hasMonster = 1;
}

void enterRoom(Room room) {
    printf("\nYou have entered the %s.\n", room.name);
    printf("%s\n", room.description);
    
    if (room.hasMonster) {
        printf("Oh no! A monster lurks here!\n");
    } else {
        printf("The room is eerie, but safe... for now.\n");
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    initializeRooms(rooms);
    
    srand(time(NULL));
    int currentRoom = 0;
    char choice[30];

    printf("Welcome to the Haunted House Simulator!\n");
    printf("You will navigate through a series of rooms filled with mystery.\n");
    
    while (1) {
        enterRoom(rooms[currentRoom]);

        printf("\nWhat do you wish to do? (move/exit): ");
        scanf("%s", choice);
        
        if (strcmp(choice, "exit") == 0) {
            printf("You decided to leave the haunted house. Perhaps that's for the best.\n");
            break;
        } else if (strcmp(choice, "move") == 0) {
            // Randomly determine the next room to move to
            currentRoom = rand() % MAX_ROOMS;
        } else {
            printf("Invalid choice! Please type 'move' or 'exit'.\n");
        }
        
        // Add a simple delay for effect
        for (volatile int i = 0; i < 100000000; i++);
    }

    printf("Thanks for playing!\n");
    return 0;
}