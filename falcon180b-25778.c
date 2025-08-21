//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10
#define MAX_ROOMS 10
#define MAX_COMMANDS 100

enum {
    LIGHT_OFF,
    LIGHT_ON,
    LIGHT_DIM
};

typedef struct {
    char name[20];
    int room;
    int state;
} Light;

typedef struct {
    char name[20];
    int room;
    int state;
} Room;

typedef struct {
    char command[20];
    int target;
    int value;
} Command;

Light lights[MAX_LIGHTS];
Room rooms[MAX_ROOMS];
Command commands[MAX_COMMANDS];

int numLights = 0;
int numRooms = 0;
int numCommands = 0;

void addLight(char* name, int room, int state) {
    strcpy(lights[numLights].name, name);
    lights[numLights].room = room;
    lights[numLights].state = state;
    numLights++;
}

void addRoom(char* name, int state) {
    strcpy(rooms[numRooms].name, name);
    rooms[numRooms].state = state;
    numRooms++;
}

void addCommand(char* command, int target, int value) {
    strcpy(commands[numCommands].command, command);
    commands[numCommands].target = target;
    commands[numCommands].value = value;
    numCommands++;
}

void executeCommand(int index) {
    int target = commands[index].target;
    int value = commands[index].value;

    if (target >= 0 && target < numLights) {
        lights[target].state = value;
    } else if (target >= numLights && target < numLights + numRooms) {
        rooms[target - numLights].state = value;
    }
}

int main() {
    addLight("Living Room Lamp", 0, LIGHT_ON);
    addLight("Bedroom Lamp", 1, LIGHT_OFF);
    addLight("Kitchen Light", 2, LIGHT_DIM);
    addRoom("Living Room", LIGHT_ON);
    addRoom("Bedroom", LIGHT_OFF);
    addRoom("Kitchen", LIGHT_DIM);
    addCommand("Turn on Living Room Lamp", 0, LIGHT_ON);
    addCommand("Turn off Bedroom Lamp", 1, LIGHT_OFF);
    addCommand("Dim Kitchen Light", 2, LIGHT_DIM);

    for (int i = 0; i < numCommands; i++) {
        executeCommand(i);
    }

    return 0;
}