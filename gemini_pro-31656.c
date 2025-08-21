//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_EXITS 4
#define MAX_DESC_LEN 100

typedef struct {
    char *name;
    char *desc;
    int exits[MAX_EXITS];
} Room;

Room rooms[MAX_ROOMS];
int numRooms = 0;

void initRooms() {
    // Create the rooms
    rooms[0].name = "The Foyer";
    rooms[0].desc = "You are in the foyer of a large house. There is a door to the north and a door to the east.";
    rooms[0].exits[0] = 1;
    rooms[0].exits[1] = 2;
    rooms[0].exits[2] = -1;
    rooms[0].exits[3] = -1;

    rooms[1].name = "The Living Room";
    rooms[1].desc = "You are in the living room. There is a door to the south and a door to the west.";
    rooms[1].exits[0] = 0;
    rooms[1].exits[1] = -1;
    rooms[1].exits[2] = 3;
    rooms[1].exits[3] = -1;

    rooms[2].name = "The Dining Room";
    rooms[2].desc = "You are in the dining room. There is a door to the south and a door to the east.";
    rooms[2].exits[0] = 0;
    rooms[2].exits[1] = 3;
    rooms[2].exits[2] = -1;
    rooms[2].exits[3] = -1;

    rooms[3].name = "The Kitchen";
    rooms[3].desc = "You are in the kitchen. There is a door to the north, a door to the west, and a door to the south.";
    rooms[3].exits[0] = 1;
    rooms[3].exits[1] = 2;
    rooms[3].exits[2] = 4;
    rooms[3].exits[3] = -1;

    rooms[4].name = "The Pantry";
    rooms[4].desc = "You are in the pantry. There is a door to the north.";
    rooms[4].exits[0] = 3;
    rooms[4].exits[1] = -1;
    rooms[4].exits[2] = -1;
    rooms[4].exits[3] = -1;

    numRooms = 5;
}

void printRoom(int roomIndex) {
    Room room = rooms[roomIndex];

    printf("You are in %s.\n", room.name);
    printf("%s\n", room.desc);

    printf("Exits:");
    for (int i = 0; i < MAX_EXITS; i++) {
        if (room.exits[i] != -1) {
            printf(" %s", rooms[room.exits[i]].name);
        }
    }
    printf("\n");
}

int main() {
    initRooms();

    int currentRoom = 0;

    while (1) {
        printRoom(currentRoom);

        char input[MAX_DESC_LEN];
        printf("> ");
        fgets(input, MAX_DESC_LEN, stdin);

        if (strcmp(input, "north\n") == 0) {
            int newRoom = rooms[currentRoom].exits[0];
            if (newRoom != -1) {
                currentRoom = newRoom;
            }
        } else if (strcmp(input, "east\n") == 0) {
            int newRoom = rooms[currentRoom].exits[1];
            if (newRoom != -1) {
                currentRoom = newRoom;
            }
        } else if (strcmp(input, "south\n") == 0) {
            int newRoom = rooms[currentRoom].exits[2];
            if (newRoom != -1) {
                currentRoom = newRoom;
            }
        } else if (strcmp(input, "west\n") == 0) {
            int newRoom = rooms[currentRoom].exits[3];
            if (newRoom != -1) {
                currentRoom = newRoom;
            }
        } else if (strcmp(input, "quit\n") == 0) {
            break;
        }
    }

    return 0;
}