//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define ROOM_NAME_LENGTH 30

typedef struct {
    char name[ROOM_NAME_LENGTH];
    int is_on;
} Room;

Room rooms[MAX_ROOMS];
int room_count = 0;

void initialize_rooms() {
    // Predefine some rooms
    strcpy(rooms[0].name, "Living Room");
    strcpy(rooms[1].name, "Bedroom");
    strcpy(rooms[2].name, "Kitchen");
    strcpy(rooms[3].name, "Bathroom");
    room_count = 4;

    // Initialize lights to off
    for (int i = 0; i < room_count; i++) {
        rooms[i].is_on = 0;
    }
}

void display_room_status() {
    printf("\nCurrent Light Status:\n");
    for (int i = 0; i < room_count; i++) {
        printf("%s: %s\n", rooms[i].name, rooms[i].is_on ? "ON" : "OFF");
    }
}

void turn_on_light(const char* room_name) {
    for (int i = 0; i < room_count; i++) {
        if (strcmp(rooms[i].name, room_name) == 0) {
            rooms[i].is_on = 1;
            printf("%s is now ON.\n", rooms[i].name);
            return;
        }
    }
    printf("Room '%s' not found!\n", room_name);
}

void turn_off_light(const char* room_name) {
    for (int i = 0; i < room_count; i++) {
        if (strcmp(rooms[i].name, room_name) == 0) {
            rooms[i].is_on = 0;
            printf("%s is now OFF.\n", rooms[i].name);
            return;
        }
    }
    printf("Room '%s' not found!\n", room_name);
}

void process_command(const char* command) {
    if (strncmp(command, "on ", 3) == 0) {
        turn_on_light(command + 3);
    } else if (strncmp(command, "off ", 4) == 0) {
        turn_off_light(command + 4);
    } else if (strcmp(command, "status") == 0) {
        display_room_status();
    } else {
        printf("Unknown command: %s\n", command);
        printf("Valid commands are: 'on <room>', 'off <room>', 'status'.\n");
    }
}

int main() {
    char command[ROOM_NAME_LENGTH + 5]; // Commands like "on Bedroom" + null character

    initialize_rooms();

    printf("Welcome to Smart Home Light Control System!\n");
    printf("You can control the lights in the following rooms:\n");
    for (int i = 0; i < room_count; i++) {
        printf("- %s\n", rooms[i].name);
    }
    printf("Available commands:\n");
    printf(" - on <room_name>\n");
    printf(" - off <room_name>\n");
    printf(" - status\n");
    printf(" - exit\n");

    while (1) {
        printf("\n> ");
        if (fgets(command, sizeof(command), stdin) != NULL) {
            // Remove newline character from the command
            command[strcspn(command, "\n")] = '\0';

            if (strcmp(command, "exit") == 0) {
                printf("Exiting Smart Home Light Control System!\n");
                break;
            }
            process_command(command);
        } else {
            printf("Error reading input.\n");
        }
    }

    return 0;
}