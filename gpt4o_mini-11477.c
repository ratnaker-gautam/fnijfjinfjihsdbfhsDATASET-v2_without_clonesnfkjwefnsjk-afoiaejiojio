//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[256];
    int isHaunted;
} Room;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].name, "Entrance Hall");
    strcpy(rooms[0].description, "A dimly lit hall with creaky floors and shadows lurking.");
    rooms[0].isHaunted = 1;

    strcpy(rooms[1].name, "Library");
    strcpy(rooms[1].description, "A dusty library filled with ancient books and whispers.");
    rooms[1].isHaunted = 1;

    strcpy(rooms[2].name, "Kitchen");
    strcpy(rooms[2].description, "A cold kitchen with rattling pots and pans.");
    rooms[2].isHaunted = 0;

    strcpy(rooms[3].name, "Bedroom");
    strcpy(rooms[3].description, "A dark bedroom with a feeling of being watched.");
    rooms[3].isHaunted = 1;

    strcpy(rooms[4].name, "Bathroom");
    strcpy(rooms[4].description, "A small bathroom, the mirror seems to fog up on its own.");
    rooms[4].isHaunted = 1;

    strcpy(rooms[5].name, "Attic");
    strcpy(rooms[5].description, "An eerie attic filled with old toys and cobwebs.");
    rooms[5].isHaunted = 1;

    strcpy(rooms[6].name, "Basement");
    strcpy(rooms[6].description, "A dark, damp basement filled with strange noises.");
    rooms[6].isHaunted = 1;

    strcpy(rooms[7].name, "Dining Room");
    strcpy(rooms[7].description, "A long dining table set for an invisible dinner party.");
    rooms[7].isHaunted = 0;

    strcpy(rooms[8].name, "Hallway");
    strcpy(rooms[8].description, "A long hallway filled with portraits whose eyes seem to follow you.");
    rooms[8].isHaunted = 1;

    strcpy(rooms[9].name, "Secret Room");
    strcpy(rooms[9].description, "A hidden room that echoes with whispers of the past.");
    rooms[9].isHaunted = 1;
}

void enterRoom(Room room) {
    printf("\nYou have entered the %s.\n", room.name);
    printf("%s\n", room.description);

    if (room.isHaunted) {
        printf("A chill runs down your spine... spooky!\n");
    } else {
        printf("It's oddly quiet here, nothing to worry about.\n");
    }
}

void exploreHallway(Room rooms[]) {
    int choice;
    int numRooms = MAX_ROOMS;

    printf("\nYou stand in a dark hallway. Here are the rooms you can enter:\n");
    for (int i = 0; i < numRooms; i++) {
        printf("%d. %s\n", i + 1, rooms[i].name);
    }
    
    printf("Choose a room to enter (1-%d): ", numRooms);
    scanf("%d", &choice);

    if (choice < 1 || choice > numRooms) {
        printf("Invalid choice. You hesitate and decide to stay put.\n");
    } else {
        enterRoom(rooms[choice - 1]);
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    initializeRooms(rooms);
    
    printf("Welcome to the Haunted House Simulator!\n");
    printf("Prepare yourself for a spooky adventure...\n");
    
    while (1) {
        exploreHallway(rooms);
        
        char response[5];
        printf("\nDo you want to explore another room? (yes/no): ");
        scanf("%s", response);
        
        if (strcmp(response, "no") == 0) {
            printf("Thanks for playing! Exit safely!\n");
            break;
        }
    }
    
    return 0;
}