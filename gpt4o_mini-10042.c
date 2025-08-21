//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define ROOM_NAME_LENGTH 50

typedef struct {
    char name[ROOM_NAME_LENGTH];
    int is_on;
    int brightness; // 0-100
} Room;

Room rooms[MAX_ROOMS];
int room_count = 0;

void add_room(const char* name) {
    if (room_count < MAX_ROOMS) {
        strncpy(rooms[room_count].name, name, ROOM_NAME_LENGTH);
        rooms[room_count].is_on = 0; // Initially off
        rooms[room_count].brightness = 0; // Initially 0 brightness
        room_count++;
        printf("Room '%s' added.\n", name);
    } else {
        printf("Maximum number of rooms reached!\n");
    }
}

void list_rooms() {
    printf("Available rooms:\n");
    for (int i = 0; i < room_count; i++) {
        printf("[%d] %s - %s (Brightness: %d)\n", i, rooms[i].name, rooms[i].is_on ? "On" : "Off", rooms[i].brightness);
    }
}

void toggle_light(int room_index) {
    if (room_index >= 0 && room_index < room_count) {
        rooms[room_index].is_on = !rooms[room_index].is_on;
        printf("Light in room '%s' is now %s.\n", rooms[room_index].name, rooms[room_index].is_on ? "On" : "Off");
    } else {
        printf("Invalid room selection.\n");
    }
}

void set_brightness(int room_index, int brightness) {
    if (room_index >= 0 && room_index < room_count) {
        if (brightness < 0 || brightness > 100) {
            printf("Brightness must be between 0 and 100.\n");
            return;
        }
        rooms[room_index].brightness = brightness;
        printf("Brightness in room '%s' set to %d.\n", rooms[room_index].name, brightness);
    } else {
        printf("Invalid room selection.\n");
    }
}

int main() {
    char command[100];
    char room_name[ROOM_NAME_LENGTH];
    int room_index, brightness;

    // Adding some default rooms
    add_room("Living Room");
    add_room("Bedroom");
    add_room("Kitchen");
    add_room("Hallway");

    while (1) {
        printf("\nSmart Home Light Control:\n");
        printf("Available commands:\n");
        printf("1. List rooms\n");
        printf("2. Toggle light\n");
        printf("3. Set brightness\n");
        printf("4. Exit\n");
        printf("Enter your command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strcmp(command, "1") == 0) {
            list_rooms();
        } else if (strcmp(command, "2") == 0) {
            printf("Enter room index to toggle: ");
            fscanf(stdin, "%d", &room_index);
            toggle_light(room_index);
            getchar(); // Consume newline
        } else if (strcmp(command, "3") == 0) {
            printf("Enter room index to set brightness: ");
            fscanf(stdin, "%d", &room_index);
            printf("Enter brightness (0-100): ");
            fscanf(stdin, "%d", &brightness);
            set_brightness(room_index, brightness);
            getchar(); // Consume newline
        } else if (strcmp(command, "4") == 0) {
            printf("Exiting app...\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}