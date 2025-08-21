//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROOMS 10

struct room {
    char name[50];
    int lights[10];
    int current_light;
};

void init_room(struct room *room) {
    for (int i = 0; i < 10; i++) {
        room->lights[i] = 0;
    }
    room->current_light = 0;
}

void print_room(struct room *room) {
    printf("Room: %s\n", room->name);
    printf("Lights: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", room->lights[i]);
    }
    printf("\nCurrent light: %d\n", room->current_light);
}

void set_light(struct room *room, int light) {
    room->current_light = light;
}

int main() {
    struct room rooms[MAX_ROOMS];

    // Initialize rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        init_room(&rooms[i]);
    }

    // Set initial lights
    set_light(&rooms[0], 1);
    set_light(&rooms[1], 2);
    set_light(&rooms[2], 3);

    // Print rooms
    printf("Current lights:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        print_room(&rooms[i]);
    }

    // Turn off lights in all rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        for (int j = 0; j < 10; j++) {
            rooms[i].lights[j] = 0;
        }
        rooms[i].current_light = 0;
    }

    // Print updated rooms
    printf("\nLights turned off in all rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        print_room(&rooms[i]);
    }

    return 0;
}