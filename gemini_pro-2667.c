//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <stdbool.h>

#define MAX_ROOMS 10
#define MAX_LIGHTS_PER_ROOM 10

typedef struct {
    char *name;
    bool state;
} Light;

typedef struct {
    char *name;
    Light lights[MAX_LIGHTS_PER_ROOM];
    int num_lights;
} Room;

Room rooms[MAX_ROOMS];
int num_rooms;

void add_room(char *name) {
    if (num_rooms >= MAX_ROOMS) {
        printf("Error: Too many rooms.\n");
        return;
    }

    rooms[num_rooms].name = strdup(name);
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

    rooms[room_index].lights[rooms[room_index].num_lights].name = strdup(light_name);
    rooms[room_index].lights[rooms[room_index].num_lights].state = false;
    rooms[room_index].num_lights++;
}

void toggle_light(char *room_name, char *light_name) {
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

    int light_index = -1;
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

    rooms[room_index].lights[light_index].state = !rooms[room_index].lights[light_index].state;
}

void print_status() {
    for (int i = 0; i < num_rooms; i++) {
        printf("Room: %s\n", rooms[i].name);
        for (int j = 0; j < rooms[i].num_lights; j++) {
            printf("  Light: %s", rooms[i].lights[j].name);
            if (rooms[i].lights[j].state) {
                printf(" (on)\n");
            } else {
                printf(" (off)\n");
            }
        }
    }
}

int main() {
    add_room("Living room");
    add_room("Kitchen");
    add_room("Bedroom");

    add_light("Living room", "Lamp");
    add_light("Living room", "Ceiling light");
    add_light("Kitchen", "Pendant light");
    add_light("Kitchen", "Under-cabinet light");
    add_light("Bedroom", "Nightstand lamp");
    add_light("Bedroom", "Ceiling fan light");

    toggle_light("Living room", "Lamp");
    toggle_light("Kitchen", "Under-cabinet light");
    toggle_light("Bedroom", "Ceiling fan light");

    print_status();

    return 0;
}