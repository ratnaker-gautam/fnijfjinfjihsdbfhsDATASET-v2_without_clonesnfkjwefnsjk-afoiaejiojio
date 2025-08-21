//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 10
#define LIGHT_ON 1
#define LIGHT_OFF 0

typedef struct {
    char name[30];     // Store the name of the room
    int lightStatus;   // Status of the light (ON/OFF)
    int brightness;    // Brightness level (0-100)
} Room;

Room smartHome[MAX_ROOMS]; // Array to hold room information
int roomCount = 0;         // Total number of rooms added

void initializeRoom(Room* room, const char* name) {
    strncpy(room->name, name, sizeof(room->name) - 1);
    room->lightStatus = LIGHT_OFF; // Initially light is OFF
    room->brightness = 0;           // Brightness is set to 0
}

void turnOnLight(Room* room) {
    room->lightStatus = LIGHT_ON;
    room->brightness = 100; // Set to maximum brightness when turned on
    printf("The light in %s is now ON.\n", room->name);
}

void turnOffLight(Room* room) {
    room->lightStatus = LIGHT_OFF;
    room->brightness = 0; // Set brightness to zero when turned off
    printf("The light in %s is now OFF.\n", room->name);
}

void setBrightness(Room* room, int level) {
    if (level < 0 || level > 100) {
        printf("Brightness level for %s must be between 0 and 100.\n", room->name);
        return;
    }
    room->brightness = level;
    if (room->lightStatus == LIGHT_ON) {
        printf("Setting brightness in %s to %d%%.\n", room->name, level);
    } else {
        printf("Can't set brightness. The light in %s is OFF.\n", room->name);
    }
}

void displayRoomStatus(const Room* room) {
    printf("Room: %s\n", room->name);
    printf("Light Status: %s\n", room->lightStatus == LIGHT_ON ? "ON" : "OFF");
    printf("Brightness Level: %d%%\n", room->brightness);
    printf("-------------------------\n");
}

void addRoom(const char* roomName) {
    if (roomCount < MAX_ROOMS) {
        initializeRoom(&smartHome[roomCount], roomName);
        roomCount++;
        printf("Room '%s' added to smart home system.\n", roomName);
    } else {
        printf("Maximum room limit reached! Cannot add '%s'.\n", roomName);
    }
}

void listRooms() {
    printf("Listing all rooms...\n");
    for (int i = 0; i < roomCount; i++) {
        displayRoomStatus(&smartHome[i]);
    }
}

void controlLights() {
    char command[50];
    printf("Enter room name and command (e.g., Living Room ON): ");
    fgets(command, sizeof(command), stdin);
    
    char roomName[30], action[10];
    sscanf(command, "%s %s", roomName, action);
    
    for (int i = 0; i < roomCount; i++) {
        if (strcmp(smartHome[i].name, roomName) == 0) {
            if (strcmp(action, "ON") == 0) {
                turnOnLight(&smartHome[i]);
            } else if (strcmp(action, "OFF") == 0) {
                turnOffLight(&smartHome[i]);
            } else if (strcmp(action, "SET") == 0) {
                int brightnessLevel;
                printf("Enter brightness level (0-100) for %s: ", roomName);
                scanf("%d", &brightnessLevel);
                setBrightness(&smartHome[i], brightnessLevel);
                getchar(); // Consume the newline character
            } else {
                printf("Unknown action for %s. Use ON, OFF, or SET.\n", roomName);
            }
            return;
        }
    }
    printf("Room '%s' not found in the system.\n", roomName);
}

int main() {
    printf("Welcome to the Smart Home Light Control System!\n");

    addRoom("Living Room");
    addRoom("Bedroom");
    addRoom("Kitchen");
    
    int choice;
    do {
        printf("Choose an option:\n");
        printf("1. List Rooms\n");
        printf("2. Control Lights\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume the newline character

        switch (choice) {
            case 1:
                listRooms();
                break;
            case 2:
                controlLights();
                break;
            case 3:
                printf("Exiting the Smart Home Light Control System. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please enter a valid option.\n");
        }
    } while (choice != 3);

    return 0;
}