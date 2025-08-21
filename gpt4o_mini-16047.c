//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 50
#define MAX_ROOMS 5

typedef struct Room {
    char description[MAX_LENGTH];
    int north;
    int south;
    int east;
    int west;
} Room;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].description, "You are in a dark room with a flickering candle.");
    rooms[0].north = 1; rooms[0].south = -1; rooms[0].east = 2; rooms[0].west = -1;

    strcpy(rooms[1].description, "You find yourself in a library filled with dusty books.");
    rooms[1].north = 3; rooms[1].south = 0; rooms[1].east = -1; rooms[1].west = -1;

    strcpy(rooms[2].description, "You enter a kitchen with strange smells wafting through the air.");
    rooms[2].north = -1; rooms[2].south = -1; rooms[2].east = -1; rooms[2].west = 0;

    strcpy(rooms[3].description, "You stand before a massive door that is slightly ajar.");
    rooms[3].north = -1; rooms[3].south = 1; rooms[3].east = -1; rooms[3].west = -1;
}

void printRoom(Room room) {
    printf("\n%s\n", room.description);
}

int getDirection() {
    int direction;
    printf("Which direction would you like to go? (1: North, 2: South, 3: East, 4: West): ");
    scanf("%d", &direction);
    return direction;
}

void moveToRoom(Room rooms[], int *currentRoom) {
    int direction = getDirection();
    switch (direction) {
        case 1:
            if (rooms[*currentRoom].north != -1) {
                *currentRoom = rooms[*currentRoom].north;
            } else {
                printf("\nYou can't go North from here.\n");
            }
            break;

        case 2:
            if (rooms[*currentRoom].south != -1) {
                *currentRoom = rooms[*currentRoom].south;
            } else {
                printf("\nYou can't go South from here.\n");
            }
            break;

        case 3:
            if (rooms[*currentRoom].east != -1) {
                *currentRoom = rooms[*currentRoom].east;
            } else {
                printf("\nYou can't go East from here.\n");
            }
            break;

        case 4:
            if (rooms[*currentRoom].west != -1) {
                *currentRoom = rooms[*currentRoom].west;
            } else {
                printf("\nYou can't go West from here.\n");
            }
            break;

        default:
            printf("\nInvalid direction!\n");
            break;
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    int currentRoom = 0;

    initializeRooms(rooms);

    printf("Welcome to the Dungeon Adventure Game!\n");

    while (1) {
        printRoom(rooms[currentRoom]);

        if (currentRoom == 3) {
            printf("\nYou have found the exit! You win!\n");
            break;
        }

        moveToRoom(rooms, &currentRoom);
    }

    printf("Thank you for playing!\n");
    return 0;
}