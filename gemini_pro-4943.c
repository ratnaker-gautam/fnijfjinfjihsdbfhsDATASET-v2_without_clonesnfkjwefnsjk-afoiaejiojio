//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: recursive
#include <stdio.h>
#include <stdbool.h>

#define MAX_ROOMS 10
#define MAX_LIGHTS_PER_ROOM 5

typedef struct {
    char name[32];
    bool lights[MAX_LIGHTS_PER_ROOM];
    int num_lights;
} room;

typedef struct {
    room rooms[MAX_ROOMS];
    int num_rooms;
} house;

void print_house(house *h) {
    for (int i = 0; i < h->num_rooms; i++) {
        printf("Room %d: %s\n", i + 1, h->rooms[i].name);
        for (int j = 0; j < h->rooms[i].num_lights; j++) {
            printf("  Light %d: %s\n", j + 1, h->rooms[i].lights[j] ? "On" : "Off");
        }
    }
}

void toggle_light(house *h, int room_index, int light_index) {
    if (room_index < 0 || room_index >= h->num_rooms) {
        return;
    }
    if (light_index < 0 || light_index >= h->rooms[room_index].num_lights) {
        return;
    }

    h->rooms[room_index].lights[light_index] = !h->rooms[room_index].lights[light_index];
}

void turn_on_light(house *h, int room_index, int light_index) {
    if (room_index < 0 || room_index >= h->num_rooms) {
        return;
    }
    if (light_index < 0 || light_index >= h->rooms[room_index].num_lights) {
        return;
    }

    h->rooms[room_index].lights[light_index] = true;
}

void turn_off_light(house *h, int room_index, int light_index) {
    if (room_index < 0 || room_index >= h->num_rooms) {
        return;
    }
    if (light_index < 0 || light_index >= h->rooms[room_index].num_lights) {
        return;
    }

    h->rooms[room_index].lights[light_index] = false;
}

int main() {
    house h = {
        .num_rooms = 3,
        .rooms = {
            {
                .name = "Living Room",
                .num_lights = 3,
                .lights = {true, false, true},
            },
            {
                .name = "Kitchen",
                .num_lights = 2,
                .lights = {false, true},
            },
            {
                .name = "Bedroom",
                .num_lights = 1,
                .lights = {true},
            },
        },
    };

    print_house(&h);

    toggle_light(&h, 0, 1);
    turn_on_light(&h, 1, 0);
    turn_off_light(&h, 2, 0);

    print_house(&h);

    return 0;
}