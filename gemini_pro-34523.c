//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100

typedef struct {
    char *name;
    int type;
    int state;
} device_t;

typedef struct {
    char *name;
    int num_devices;
    device_t devices[MAX_DEVICES];
} room_t;

typedef struct {
    char *name;
    int num_rooms;
    room_t rooms[MAX_DEVICES];
} house_t;

void print_house(house_t *house) {
    printf("House: %s\n", house->name);
    for (int i = 0; i < house->num_rooms; i++) {
        printf("    Room: %s\n", house->rooms[i].name);
        for (int j = 0; j < house->rooms[i].num_devices; j++) {
            printf("        Device: %s (%d, %d)\n", house->rooms[i].devices[j].name, house->rooms[i].devices[j].type, house->rooms[i].devices[j].state);
        }
    }
}

int main() {
    house_t house = {
        .name = "My House",
        .num_rooms = 3,
        .rooms = {
            {
                .name = "Living Room",
                .num_devices = 3,
                .devices = {
                    {
                        .name = "TV",
                        .type = 0,
                        .state = 0,
                    },
                    {
                        .name = "Lights",
                        .type = 1,
                        .state = 1,
                    },
                    {
                        .name = "AC",
                        .type = 2,
                        .state = 0,
                    },
                },
            },
            {
                .name = "Bedroom",
                .num_devices = 2,
                .devices = {
                    {
                        .name = "Lights",
                        .type = 1,
                        .state = 0,
                    },
                    {
                        .name = "Fan",
                        .type = 3,
                        .state = 1,
                    },
                },
            },
            {
                .name = "Kitchen",
                .num_devices = 1,
                .devices = {
                    {
                        .name = "Refrigerator",
                        .type = 4,
                        .state = 1,
                    },
                },
            },
        },
    };

    print_house(&house);

    return 0;
}