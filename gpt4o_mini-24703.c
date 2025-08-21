//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 5
#define ROOM_NAME_LENGTH 50

typedef struct {
    char name[ROOM_NAME_LENGTH];
    int status; // 1 for ON, 0 for OFF
} Room;

void displayMenu() {
    printf("\n*** Smart Home Light Control ***\n");
    printf("1. Turn ON Light\n");
    printf("2. Turn OFF Light\n");
    printf("3. Show Room Status\n");
    printf("4. Exit\n");
    printf("Please select an option: ");
}

void initializeRooms(Room *rooms) {
    strcpy(rooms[0].name, "Living Room");
    strcpy(rooms[1].name, "Kitchen");
    strcpy(rooms[2].name, "Bedroom");
    strcpy(rooms[3].name, "Bathroom");
    strcpy(rooms[4].name, "Garage");

    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].status = 0; // Start with lights OFF
    }
}

void allRoomStatus(Room *rooms) {
    printf("\n*** Room Status ***\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%s: %s\n", rooms[i].name, rooms[i].status ? "ON" : "OFF");
    }
}

void turnOnLight(Room *rooms) {
    char roomName[ROOM_NAME_LENGTH];
    printf("Enter the room name to turn ON the light: ");
    scanf(" %[^\n]s", roomName);

    for (int i = 0; i < MAX_ROOMS; i++) {
        if (strcmp(rooms[i].name, roomName) == 0) {
            rooms[i].status = 1;
            printf("The light in %s is now ON.\n", rooms[i].name);
            return;
        }
    }
    printf("Room not found!\n");
}

void turnOffLight(Room *rooms) {
    char roomName[ROOM_NAME_LENGTH];
    printf("Enter the room name to turn OFF the light: ");
    scanf(" %[^\n]s", roomName);

    for (int i = 0; i < MAX_ROOMS; i++) {
        if (strcmp(rooms[i].name, roomName) == 0) {
            rooms[i].status = 0;
            printf("The light in %s is now OFF.\n", rooms[i].name);
            return;
        }
    }
    printf("Room not found!\n");
}

int main() {
    Room rooms[MAX_ROOMS];
    int choice;

    initializeRooms(rooms);

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                turnOnLight(rooms);
                break;
            case 2:
                turnOffLight(rooms);
                break;
            case 3:
                allRoomStatus(rooms);
                break;
            case 4:
                printf("Exiting the Smart Home Light Control System. Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid choice! Please select a valid option.\n");
        }
    }

    return 0;
}