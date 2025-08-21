//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 3

typedef struct {
    char name[30];
    char description[100];
    int isHaunted;
} Room;

typedef struct {
    char name[30];
    char effect[100];
} Item;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].name, "Entrance");
    strcpy(rooms[0].description, "You stand at the entrance of a dark, eerie house.");
    rooms[0].isHaunted = 0; 

    strcpy(rooms[1].name, "Hallway");
    strcpy(rooms[1].description, "A long, dark hallway filled with cobwebs.");
    rooms[1].isHaunted = 1; 

    strcpy(rooms[2].name, "Kitchen");
    strcpy(rooms[2].description, "An abandoned kitchen with old, rusty appliances.");
    rooms[2].isHaunted = 1; 

    strcpy(rooms[3].name, "Living Room");
    strcpy(rooms[3].description, "A dusty living room with furniture covered in sheets.");
    rooms[3].isHaunted = 0; 

    strcpy(rooms[4].name, "Basement");
    strcpy(rooms[4].description, "A dark and damp basement filled with the sound of dripping water.");
    rooms[4].isHaunted = 1; 
}

void initializeItems(Item items[]) {
    strcpy(items[0].name, "Candles");
    strcpy(items[0].effect, "Light up dark areas.");

    strcpy(items[1].name, "Flashlight");
    strcpy(items[1].effect, "Brighten your surroundings.");

    strcpy(items[2].name, "Old Key");
    strcpy(items[2].effect, "Unlock mysterious doors.");
}

void displayRoom(Room room) {
    printf("\nYou have entered the %s.\n", room.name);
    printf("%s\n", room.description);
}

void encounterHaunting() {
    int randomEffect = rand() % 3;
    switch (randomEffect) {
        case 0:
            printf("A ghostly figure appears and vanishes!\n");
            break;
        case 1:
            printf("You hear eerie whispers around you!\n");
            break;
        case 2:
            printf("Suddenly, the lights flicker ominously!\n");
            break;
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    Item items[MAX_ITEMS];
    int currentRoom = 0;
    char command[30];

    srand(time(NULL));
    initializeRooms(rooms);
    initializeItems(items);

    while (1) {
        displayRoom(rooms[currentRoom]);
        if (rooms[currentRoom].isHaunted) {
            encounterHaunting();
        }

        printf("\nWhat would you like to do? (explore, items, exit): ");
        scanf("%s", command);

        if (strcmp(command, "explore") == 0) {
            if (currentRoom < MAX_ROOMS - 1) {
                currentRoom++;
            } else {
                printf("You've reached the end of the house. There's nowhere else to go!\n");
            }
        } else if (strcmp(command, "items") == 0) {
            printf("You have the following items:\n");
            for (int i = 0; i < MAX_ITEMS; i++) {
                printf("- %s: %s\n", items[i].name, items[i].effect);
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Thank you for visiting the Haunted House! Goodbye!\n");
            break;
        } else {
            printf("Invalid command! Try again.\n");
        }
    }

    return 0;
}