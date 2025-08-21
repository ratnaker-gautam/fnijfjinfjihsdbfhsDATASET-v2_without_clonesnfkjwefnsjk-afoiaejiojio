//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define ROOM_COUNT 5
#define CMD_LENGTH 256

typedef enum {
    OFF,
    ON
} LightState;

typedef struct {
    char name[30];
    LightState state;
} Room;

void initializeRooms(Room *rooms) {
    const char *roomNames[ROOM_COUNT] = {"Living Room", "Kitchen", "Bedroom", "Bathroom", "Garage"};
    for (int i = 0; i < ROOM_COUNT; i++) {
        strcpy(rooms[i].name, roomNames[i]);
        rooms[i].state = OFF;
    }
}

void toggleLight(Room *room) {
    room->state = (room->state == OFF) ? ON : OFF;
}

void displayRoomStates(const Room *rooms) {
    printf("\n--- Current Light States ---\n");
    for (int i = 0; i < ROOM_COUNT; i++) {
        printf("%s: %s\n", rooms[i].name, rooms[i].state == ON ? "ON" : "OFF");
    }
    printf("----------------------------\n");
}

void executeCommand(const char *command, Room *rooms) {
    int roomIndex = -1;

    if (sscanf(command, "turn on %d", &roomIndex) == 1 || sscanf(command, "turn off %d", &roomIndex) == 1) {
        if (roomIndex < 0 || roomIndex >= ROOM_COUNT) {
            printf("Invalid room number. Please use a number between 0 and %d.\n", ROOM_COUNT - 1);
            return;
        }
        if (strstr(command, "on")) {
            rooms[roomIndex].state = ON;
            printf("The light in %s has been turned ON.\n", rooms[roomIndex].name);
        } else {
            rooms[roomIndex].state = OFF;
            printf("The light in %s has been turned OFF.\n", rooms[roomIndex].name);
        }
    } else {
        printf("Unknown command: '%s'. Please use 'turn on <room number>' or 'turn off <room number>'.\n", command);
    }

    displayRoomStates(rooms);
}

void waitForCommands(Room *rooms) {
    char command[CMD_LENGTH];
    while (1) {
        printf("\nEnter your command: ");
        if (fgets(command, CMD_LENGTH, stdin) != NULL) {
            command[strcspn(command, "\n")] = 0; // Remove newline character
            executeCommand(command, rooms);
        }
    }
}

int main() {
    Room rooms[ROOM_COUNT];
    initializeRooms(rooms);
    displayRoomStates(rooms);
    
    printf("Welcome to the Mind-Bending Smart Light Control System!\n");
    printf("You can control the lights by using the commands:\n");
    printf("'turn on <room number>' or 'turn off <room number>'\n");
    printf("For example: 'turn on 0' to turn on the light in the Living Room.\n\n");
    
    waitForCommands(rooms);
    
    return 0;
}