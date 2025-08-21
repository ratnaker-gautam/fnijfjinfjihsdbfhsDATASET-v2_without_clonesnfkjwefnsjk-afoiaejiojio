//MISTRAL-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define ROOM_DESC_LEN 80

typedef struct {
    char name[20];
    char desc[ROOM_DESC_LEN];
    char exits[4][20];
} Room;

Room rooms[MAX_ROOMS];

void initRooms() {
    int i;

    strcpy(rooms[0].name, "Kitchen");
    strcpy(rooms[0].desc, "You are in the kitchen. There is a table with a knife on it. Exits: north, east.");
    strcpy(rooms[0].exits[0], "pantry");
    strcpy(rooms[0].exits[1], "livingroom");

    strcpy(rooms[1].name, "Pantry");
    strcpy(rooms[1].desc, "You are in the pantry. There are shelves with food. Exits: south, west.");
    strcpy(rooms[1].exits[0], "kitchen");
    strcpy(rooms[1].exits[1], "storage_room");

    // Initialize other rooms here

    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].exits[2][0] = '\0';
        rooms[i].exits[3][0] = '\0';
    }
}

void printRoomDesc(int roomNum) {
    printf("%s\n%s\n", rooms[roomNum].name, rooms[roomNum].desc);
}

int main() {
    int currentRoom = 0;
    char command[20];

    initRooms();

    while (1) {
        printRoomDesc(currentRoom);
        printf("> ");
        scanf("%s", command);

        if (strcmp(command, "quit") == 0) {
            break;
        } else if (strcmp(command, "go") == 0) {
            int dirIndex;
            sscanf(command, "go %s", command);

            for (int i = 0; i < 4; i++) {
                if (strcmp(rooms[currentRoom].exits[i], command) == 0) {
                    dirIndex = i;
                    break;
                }
            }

            if (dirIndex == 4) {
                printf("You cannot go that way.\n");
            } else {
                currentRoom = dirIndex;
            }
        } else {
            printf("I don't understand that command.\n");
        }
    }

    return 0;
}