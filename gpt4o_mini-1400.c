//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_ROOM_LENGTH 50

typedef struct {
    char name[MAX_ROOM_LENGTH];
    int light_status; // 1 for on, 0 for off
    int door_status;  // 1 for opened, 0 for closed
    int fire_status;  // 1 for lit, 0 for extinguished
} Room;

void toggle_light(Room *room) {
    room->light_status = !room->light_status;
    printf("The light in the %s is now %s.\n", room->name, room->light_status ? "illuminated" : "darkened");
}

void toggle_door(Room *room) {
    room->door_status = !room->door_status;
    printf("The door to the %s is now %s.\n", room->name, room->door_status ? "opened" : "closed");
}

void toggle_fire(Room *room) {
    room->fire_status = !room->fire_status;
    printf("The hearth in the %s is now %s.\n", room->name, room->fire_status ? "ablaze" : "extinguished");
}

void show_status(Room *room) {
    printf("Status of the %s:\n", room->name);
    printf("- Light: %s\n", room->light_status ? "Illuminated" : "Darkened");
    printf("- Door: %s\n", room->door_status ? "Opened" : "Closed");
    printf("- Hearth: %s\n", room->fire_status ? "Ablaze" : "Extinguished");
}

int main() {
    Room livingRoom = {"Great Hall", 0, 0, 1}; // Start with light off, door closed, fire lit
    char command[MAX_COMMAND_LENGTH];

    printf("Hark! Welcome to thy medieval home automation.\n");
    printf("In the Great Hall of thy castle, you may command the chambers thou wishest.\n");

    while (1) {
        printf("\nEnter thy command (light, door, fire, status, or exit): ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "light") == 0) {
            toggle_light(&livingRoom);
        } else if (strcmp(command, "door") == 0) {
            toggle_door(&livingRoom);
        } else if (strcmp(command, "fire") == 0) {
            toggle_fire(&livingRoom);
        } else if (strcmp(command, "status") == 0) {
            show_status(&livingRoom);
        } else if (strcmp(command, "exit") == 0) {
            printf("Farewell, noble lord or lady. Until we meet again!\n");
            break;
        } else {
            printf("Alas! I understand not thine command. Try again, traveler.\n");
        }
    }

    return 0;
}