//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_ROOMS 10

typedef struct {
    char *name;
    bool is_on;
} Room;

Room rooms[MAX_ROOMS];

void init_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].name = NULL;
        rooms[i].is_on = false;
    }
}

void free_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].name != NULL) {
            free(rooms[i].name);
        }
    }
}

void add_room(char *name) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].name == NULL) {
            rooms[i].name = name;
            rooms[i].is_on = false;
            return;
        }
    }
}

void remove_room(char *name) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].name != NULL && strcmp(rooms[i].name, name) == 0) {
            free(rooms[i].name);
            rooms[i].name = NULL;
            rooms[i].is_on = false;
            return;
        }
    }
}

void toggle_room(char *name) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].name != NULL && strcmp(rooms[i].name, name) == 0) {
            rooms[i].is_on = !rooms[i].is_on;
            return;
        }
    }
}

void print_rooms() {
    printf("Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].name != NULL) {
            printf("  %s: %s\n", rooms[i].name, rooms[i].is_on ? "on" : "off");
        }
    }
}

int main() {
    // Initialize the rooms.
    init_rooms();

    // Add some rooms.
    add_room("Living Room");
    add_room("Kitchen");
    add_room("Bedroom");

    // Print the rooms.
    print_rooms();

    // Toggle the light in the living room.
    toggle_room("Living Room");

    // Print the rooms again.
    print_rooms();

    // Free the rooms.
    free_rooms();

    return 0;
}