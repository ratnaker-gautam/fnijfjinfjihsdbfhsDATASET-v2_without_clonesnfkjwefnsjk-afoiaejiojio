//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5

typedef struct {
    char name[30];
    char description[256];
    int hasMonster;
} Room;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].name, "Entrance Hall");
    strcpy(rooms[0].description, "You stand in a large entrance hall. The air is thick with dust.");
    rooms[0].hasMonster = 1;

    strcpy(rooms[1].name, "Library");
    strcpy(rooms[1].description, "Rows of ancient books line the walls. Shadows lurk in the corners.");
    rooms[1].hasMonster = 0;

    strcpy(rooms[2].name, "Dining Room");
    strcpy(rooms[2].description, "A grand table is set, but the food looks spoiled. Beware!");
    rooms[2].hasMonster = 1;

    strcpy(rooms[3].name, "Basement");
    strcpy(rooms[3].description, "You hear faint whispers echoing in the cold and dark basement.");
    rooms[3].hasMonster = 1;

    strcpy(rooms[4].name, "Attic");
    strcpy(rooms[4].description, "Dusty old trunks are scattered around. Something feels off.");
    rooms[4].hasMonster = 0;
}

void printRoom(Room room) {
    printf("\nYou enter the %s:\n", room.name);
    printf("%s\n", room.description);
    if (room.hasMonster) {
        printf("There's a monster here!\n");
    } else {
        printf("It's safe, for now...\n");
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    int currentRoomIndex = 0;
    char choice[10];
    
    srand(time(0)); // Seed for random number generation
    initializeRooms(rooms);

    printf("Welcome to the Haunted House Simulator!\n");
    
    while (1) {
        printRoom(rooms[currentRoomIndex]);

        if (rooms[currentRoomIndex].hasMonster) {
            printf("Would you like to (f)lee or (f)ight? ");
        } else {
            printf("Would you like to (e)xplore another room or (e)xit? ");
        }

        scanf("%s", choice);

        // Room exploration logic
        if (strcmp(choice, "e") == 0) {
            int nextRoom;
            
            do {
                nextRoom = rand() % MAX_ROOMS;
            } while (nextRoom == currentRoomIndex); // Ensure we go to a different room

            currentRoomIndex = nextRoom;
        } else if (strcmp(choice, "f") == 0 && rooms[currentRoomIndex].hasMonster) {
            printf("You bravely fight the monster and win! It flees the room.\n");
            rooms[currentRoomIndex].hasMonster = 0; // Monster flees after fighting
        } else if (strcmp(choice, "f") == 0) {
            printf("There is no monster to fight here!\n");
        } else {
            printf("Invalid choice. Try again.\n");
        }

        // Check for exit
        if (strcmp(choice, "e") == 0 && currentRoomIndex == 0) {
            printf("You have exited the haunted house. Thanks for playing!\n");
            break;
        }
    }

    return 0;
}