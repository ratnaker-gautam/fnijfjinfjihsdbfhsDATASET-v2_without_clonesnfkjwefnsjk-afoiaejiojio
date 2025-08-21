//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_LIGHTS_PER_ROOM 5

typedef struct {
    bool on;
    char name[20];
} Light;

typedef struct {
    char name[20];
    int num_lights;
    Light lights[MAX_LIGHTS_PER_ROOM];
} Room;

Room rooms[MAX_ROOMS];
int num_rooms = 0;

void add_room(char *name) {
    if (num_rooms >= MAX_ROOMS) {
        printf("Error: Too many rooms.\n");
        return;
    }

    strcpy(rooms[num_rooms].name, name);
    rooms[num_rooms].num_lights = 0;
    num_rooms++;
}

void add_light(char *room_name, char *light_name) {
    int room_index = -1;

    for (int i = 0; i < num_rooms; i++) {
        if (strcmp(rooms[i].name, room_name) == 0) {
            room_index = i;
            break;
        }
    }

    if (room_index == -1) {
        printf("Error: Room not found.\n");
        return;
    }

    if (rooms[room_index].num_lights >= MAX_LIGHTS_PER_ROOM) {
        printf("Error: Too many lights in room.\n");
        return;
    }

    strcpy(rooms[room_index].lights[rooms[room_index].num_lights].name, light_name);
    rooms[room_index].lights[rooms[room_index].num_lights].on = false;
    rooms[room_index].num_lights++;
}

void toggle_light(char *room_name, char *light_name) {
    int room_index = -1;
    int light_index = -1;

    for (int i = 0; i < num_rooms; i++) {
        if (strcmp(rooms[i].name, room_name) == 0) {
            room_index = i;
            break;
        }
    }

    if (room_index == -1) {
        printf("Error: Room not found.\n");
        return;
    }

    for (int i = 0; i < rooms[room_index].num_lights; i++) {
        if (strcmp(rooms[room_index].lights[i].name, light_name) == 0) {
            light_index = i;
            break;
        }
    }

    if (light_index == -1) {
        printf("Error: Light not found.\n");
        return;
    }

    rooms[room_index].lights[light_index].on = !rooms[room_index].lights[light_index].on;
}

void print_status() {
    for (int i = 0; i < num_rooms; i++) {
        printf("Room: %s\n", rooms[i].name);
        for (int j = 0; j < rooms[i].num_lights; j++) {
            printf("  Light: %s, Status: %s\n",
                   rooms[i].lights[j].name,
                   rooms[i].lights[j].on ? "On" : "Off");
        }
    }
}

int main() {
    add_room("Living Room");
    add_room("Bedroom");
    add_room("Kitchen");

    add_light("Living Room", "Ceiling Light");
    add_light("Living Room", "Lamp");
    add_light("Bedroom", "Bedside Lamp");
    add_light("Bedroom", "Closet Light");
    add_light("Kitchen", "Overhead Light");
    add_light("Kitchen", "Under Cabinet Light");

    toggle_light("Living Room", "Ceiling Light");
    toggle_light("Bedroom", "Bedside Lamp");
    toggle_light("Kitchen", "Overhead Light");

    print_status();

    return 0;
}