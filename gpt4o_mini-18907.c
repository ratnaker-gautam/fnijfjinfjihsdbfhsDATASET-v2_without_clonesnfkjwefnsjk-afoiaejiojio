//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_ROOMS 5
#define MAX_LIGHTS_PER_ROOM 5

typedef struct {
    char name[30];
    int status; // 1 for ON, 0 for OFF
} Light;

typedef struct {
    char name[30];
    Light lights[MAX_LIGHTS_PER_ROOM];
    int light_count;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int room_count;
} SmartHome;

void initializeHome(SmartHome *home) {
    home->room_count = 0;
}

void addRoom(SmartHome *home, const char *roomName) {
    if (home->room_count < MAX_ROOMS) {
        strcpy(home->rooms[home->room_count].name, roomName);
        home->rooms[home->room_count].light_count = 0;
        home->room_count++;
        printf("Room '%s' added successfully.\n", roomName);
    } else {
        printf("Cannot add more rooms. Maximum room limit reached.\n");
    }
}

void addLightToRoom(SmartHome *home, const char *roomName, const char *lightName) {
    for (int i = 0; i < home->room_count; i++) {
        if (strcmp(home->rooms[i].name, roomName) == 0) {
            if (home->rooms[i].light_count < MAX_LIGHTS_PER_ROOM) {
                strcpy(home->rooms[i].lights[home->rooms[i].light_count].name, lightName);
                home->rooms[i].lights[home->rooms[i].light_count].status = 0;
                home->rooms[i].light_count++;
                printf("Light '%s' added to room '%s'.\n", lightName, roomName);
            } else {
                printf("Cannot add more lights to room '%s'. Maximum light limit reached.\n", roomName);
            }
            return;
        }
    }
    printf("Room '%s' not found.\n", roomName);
}

void toggleLight(SmartHome *home, const char *roomName, const char *lightName) {
    for (int i = 0; i < home->room_count; i++) {
        if (strcmp(home->rooms[i].name, roomName) == 0) {
            for (int j = 0; j < home->rooms[i].light_count; j++) {
                if (strcmp(home->rooms[i].lights[j].name, lightName) == 0) {
                    home->rooms[i].lights[j].status = !home->rooms[i].lights[j].status;
                    const char *status = home->rooms[i].lights[j].status ? "ON" : "OFF";
                    printf("Light '%s' in room '%s' is now %s.\n", lightName, roomName, status);
                    return;
                }
            }
            printf("Light '%s' not found in room '%s'.\n", lightName, roomName);
            return;
        }
    }
    printf("Room '%s' not found.\n", roomName);
}

void displayHomeStatus(SmartHome *home) {
    printf("Smart Home Status:\n");
    for (int i = 0; i < home->room_count; i++) {
        printf("Room: %s\n", home->rooms[i].name);
        for (int j = 0; j < home->rooms[i].light_count; j++) {
            const char *status = home->rooms[i].lights[j].status ? "ON" : "OFF";
            printf("\tLight: %s is %s\n", home->rooms[i].lights[j].name, status);
        }
    }
}

int main() {
    SmartHome myHome;
    initializeHome(&myHome);
    
    addRoom(&myHome, "Living Room");
    addRoom(&myHome, "Bedroom");
    addRoom(&myHome, "Kitchen");

    addLightToRoom(&myHome, "Living Room", "Ceiling Light");
    addLightToRoom(&myHome, "Living Room", "Table Lamp");
    addLightToRoom(&myHome, "Bedroom", "Bedside Light");
    addLightToRoom(&myHome, "Kitchen", "Overhead Light");

    displayHomeStatus(&myHome);

    toggleLight(&myHome, "Living Room", "Ceiling Light");
    toggleLight(&myHome, "Bedroom", "Bedside Light");
    toggleLight(&myHome, "Kitchen", "Overhead Light");

    displayHomeStatus(&myHome);
    
    return 0;
}