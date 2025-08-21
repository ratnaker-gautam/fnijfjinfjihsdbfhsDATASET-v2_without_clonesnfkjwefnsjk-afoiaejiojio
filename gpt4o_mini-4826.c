//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_ROOMS 10
#define LIGHT_STATE_ON "ON"
#define LIGHT_STATE_OFF "OFF"

typedef struct {
    char name[50];
    char lightState[4]; // "ON" or "OFF"
} Room;

Room rooms[MAX_ROOMS];
int roomCount = 0;

// Function to add a new room
void addRoom(const char *roomName) {
    if (roomCount < MAX_ROOMS) {
        strncpy(rooms[roomCount].name, roomName, sizeof(rooms[roomCount].name) - 1);
        rooms[roomCount].lightState[0] = '\0'; // Initialize light state to empty
        roomCount++;
        printf("A gentle light appears in the peaceful room of %s.\n", roomName);
    } else {
        printf("Alas, the realm of rooms is already full.\n");
    }
}

// Function to turn light on in a room
void turnLightOn(const char *roomName) {
    for (int i = 0; i < roomCount; i++) {
        if (strcmp(rooms[i].name, roomName) == 0) {
            strncpy(rooms[i].lightState, LIGHT_STATE_ON, sizeof(rooms[i].lightState) - 1);
            printf("The light in the serene room of %s is now softly glowing.\n", roomName);
            return;
        }
    }
    printf("The room of %s does not exist in this tranquil abode.\n", roomName);
}

// Function to turn light off in a room
void turnLightOff(const char *roomName) {
    for (int i = 0; i < roomCount; i++) {
        if (strcmp(rooms[i].name, roomName) == 0) {
            strncpy(rooms[i].lightState, LIGHT_STATE_OFF, sizeof(rooms[i].lightState) - 1);
            printf("The light in the peaceful room of %s has gently faded away.\n", roomName);
            return;
        }
    }
    printf("The room of %s is a mystery in this comforting realm.\n", roomName);
}

// Function to display the current light states of all rooms
void displayLightStates() {
    if (roomCount == 0) {
        printf("The abode is empty, without rooms to illuminate.\n");
        return;
    }

    printf("Here are the luminous states in our tranquil dwelling:\n");
    for (int i = 0; i < roomCount; i++) {
        printf("  Room: %s, Light: %s\n", rooms[i].name, rooms[i].lightState[0] == '\0' ? "UNKNOWN" : rooms[i].lightState);
    }
}

// Function to interactively control the lights in the home
void controlLights() {
    char command[100];
    char roomName[50];

    printf("Welcome to the serene light control program.\n");
    printf("Enter commands to control the lights. Type 'EXIT' to leave.\n");

    while (1) {
        printf("\n> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove newline character

        if (strcmp(command, "EXIT") == 0) {
            printf("Exiting the peaceful light control. Until next time...\n");
            break;
        }

        if (sscanf(command, "ADD %49s", roomName) == 1) {
            addRoom(roomName);
        } else if (sscanf(command, "ON %49s", roomName) == 1) {
            turnLightOn(roomName);
        } else if (sscanf(command, "OFF %49s", roomName) == 1) {
            turnLightOff(roomName);
        } else if (strcmp(command, "STATUS") == 0) {
            displayLightStates();
        } else {
            printf("Invalid command. Try 'ADD [room]', 'ON [room]', 'OFF [room]', or 'STATUS'.\n");
        }
    }
}

int main() {
    controlLights();
    return 0;
}