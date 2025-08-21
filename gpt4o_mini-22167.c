//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define ROOM_NAME_LENGTH 20

typedef struct {
    char name[ROOM_NAME_LENGTH];
    int isOn;
} Room;

Room rooms[MAX_ROOMS];
int roomCount = 0;

void addRoom(const char* name) {
    if (roomCount < MAX_ROOMS) {
        strncpy(rooms[roomCount].name, name, ROOM_NAME_LENGTH);
        rooms[roomCount].isOn = 0; // Initially off
        roomCount++;
        printf("Room '%s' added.\n", name);
    } else {
        printf("Cannot add more rooms. Maximum limit reached.\n");
    }
}

void toggleLight(char* roomName) {
    for (int i = 0; i < roomCount; i++) {
        if (strcmp(rooms[i].name, roomName) == 0) {
            rooms[i].isOn = !rooms[i].isOn;
            printf("The light in '%s' is now %s.\n", roomName, rooms[i].isOn ? "ON" : "OFF");
            return;
        }
    }
    printf("Room '%s' not found.\n", roomName);
}

void checkLightStatus(char* roomName) {
    for (int i = 0; i < roomCount; i++) {
        if (strcmp(rooms[i].name, roomName) == 0) {
            printf("The light in '%s' is currently %s.\n", roomName, rooms[i].isOn ? "ON" : "OFF");
            return;
        }
    }
    printf("Room '%s' not found.\n", roomName);
}

void listRooms() {
    if (roomCount == 0) {
        printf("No rooms available.\n");
        return;
    }
    
    printf("Available rooms:\n");
    for (int i = 0; i < roomCount; i++) {
        printf("  - %s: Light is currently %s\n", rooms[i].name, rooms[i].isOn ? "ON" : "OFF");
    }
}

int main() {
    char command[100];
    char roomName[ROOM_NAME_LENGTH];
    char roomAdd[ROOM_NAME_LENGTH];

    printf("Welcome to the Smart Home Light Control System!\n");

    // Adding some initial rooms
    addRoom("Living Room");
    addRoom("Bedroom");
    addRoom("Kitchen");
    
    while (1) {
        printf("\nEnter command (add, toggle, status, list, exit): ");
        fgets(command, sizeof(command), stdin);
        sscanf(command, "%s", command);
            
        if (strcmp(command, "add") == 0) {
            printf("Enter room name to add: ");
            fgets(roomAdd, sizeof(roomAdd), stdin);
            roomAdd[strcspn(roomAdd, "\n")] = 0; // Remove newline
            addRoom(roomAdd);
        } else if (strcmp(command, "toggle") == 0) {
            printf("Enter room name to toggle light: ");
            fgets(roomName, sizeof(roomName), stdin);
            roomName[strcspn(roomName, "\n")] = 0; // Remove newline
            toggleLight(roomName);
        } else if (strcmp(command, "status") == 0) {
            printf("Enter room name to check light status: ");
            fgets(roomName, sizeof(roomName), stdin);
            roomName[strcspn(roomName, "\n")] = 0; // Remove newline
            checkLightStatus(roomName);
        } else if (strcmp(command, "list") == 0) {
            listRooms();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Smart Home Light Control System. Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}