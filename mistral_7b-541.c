//MISTRAL-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 256
#define MAX_COMMAND 32
#define MAX_ROOM 10

typedef struct {
    char name[MAX_LINE];
    char description[MAX_LINE];
    char* exits;
} Room;

Room rooms[MAX_ROOM];
int numRooms = 0;

void createRoom(char* name, char* description) {
    Room newRoom;
    strcpy(newRoom.name, name);
    strcpy(newRoom.description, description);
    newRoom.exits = NULL;

    rooms[numRooms++] = newRoom;
}

void addExit(char* roomName, char* direction, char* exitRoomName) {
    int i;
    for (i = 0; i < numRooms; i++) {
        if (strcmp(rooms[i].name, roomName) == 0) {
            Room* room = &rooms[i];
            size_t len = strlen(room->exits) + strlen(direction) + strlen(exitRoomName) + 2;
            room->exits = realloc(room->exits, len);
            strcat(room->exits, " ");
            strcat(room->exits, direction);
            strcat(room->exits, exitRoomName);
            break;
        }
    }
}

void describeRoom(char* roomName) {
    int i;
    for (i = 0; i < numRooms; i++) {
        if (strcmp(rooms[i].name, roomName) == 0) {
            printf("%s\n%s\n", rooms[i].name, rooms[i].description);
            printf("%s\n", rooms[i].exits);
            return;
        }
    }

    printf("Room not found.\n");
}

int main() {
    createRoom("castle", "You are in the grand castle's main hall. To the north is the throne room, to the south is the kitchen.\n");
    createRoom("kitchen", "You are in the castle's kitchen. To the north is the main hall.\n");

    addExit("castle", "north", "kitchen");
    addExit("kitchen", "south", "castle");

    char command[MAX_COMMAND];
    char roomName[MAX_LINE];
    while (1) {
        printf("> ");
        fgets(command, MAX_COMMAND, stdin);
        command[strlen(command) - 1] = '\0';

        sscanf(command, "%s %s", command, roomName);

        if (strcmp(command, "go") == 0) {
            describeRoom(roomName);
            continue;
        }

        if (strcmp(command, "quit") == 0) {
            break;
        }

        printf("Unknown command.\n");
    }

    return 0;
}