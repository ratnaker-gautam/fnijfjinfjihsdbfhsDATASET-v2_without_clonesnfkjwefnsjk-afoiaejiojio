//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define ROOM_NAME_LENGTH 30

typedef struct {
    char name[ROOM_NAME_LENGTH];
    char description[100];
    int hasTreasure;
    int hasTrap;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    // Room 1
    strcpy(rooms[0].name, "Dark Cave");
    strcpy(rooms[0].description, "You are in a dark, damp cave. There are strange noises echoing around you.");
    rooms[0].hasTreasure = 1;
    rooms[0].hasTrap = 0;

    // Room 2
    strcpy(rooms[1].name, "Haunted Hall");
    strcpy(rooms[1].description, "This hall is filled with old portraits that seem to watch you.");
    rooms[1].hasTreasure = 0;
    rooms[1].hasTrap = 1;

    // Room 3
    strcpy(rooms[2].name, "Treasure Room");
    strcpy(rooms[2].description, "You can see piles of gold and jewels glittering in the dim light.");
    rooms[2].hasTreasure = 1;
    rooms[2].hasTrap = 0;

    // Room 4
    strcpy(rooms[3].name, "Spider Lair");
    strcpy(rooms[3].description, "Giant spider webs cover the walls. You might not be alone here.");
    rooms[3].hasTreasure = 0;
    rooms[3].hasTrap = 1;

    // Room 5
    strcpy(rooms[4].name, "Exit");
    strcpy(rooms[4].description, "Congratulations! You can escape the dungeon from here.");
    rooms[4].hasTreasure = 0;
    rooms[4].hasTrap = 0;
}

void enterRoom(int roomIndex) {
    printf("\nYou entered the: %s\n", rooms[roomIndex].name);
    printf("%s\n", rooms[roomIndex].description);

    if (rooms[roomIndex].hasTreasure) {
        printf("You found a treasure!\n");
        rooms[roomIndex].hasTreasure = 0; // Treasure can only be taken once
    }

    if (rooms[roomIndex].hasTrap) {
        printf("Oh no! You triggered a trap!\n");
        exit(0); // Game over
    }
}

int chooseRoom() {
    int roomIndex;
    printf("Choose a room (0-4): ");
    scanf("%d", &roomIndex);

    if(roomIndex < 0 || roomIndex >= MAX_ROOMS){
        printf("Invalid room choice! Try again.\n");
        return chooseRoom(); // Recursive call until valid input
    }

    return roomIndex;
}

int main() {
    srand(time(NULL)); // Seed for random operations
    initializeRooms();
    
    printf("Welcome to the Dungeon Adventure Game!\n");

    while (1) {
        int roomIndex = chooseRoom();
        if (roomIndex == 4) { // If the player chooses to exit
            printf("You have escaped the dungeon! Congratulations!\n");
            break;
        }
        enterRoom(roomIndex);
    }

    return 0;
}