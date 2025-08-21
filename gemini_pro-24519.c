//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: Claude Shannon
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

enum { LIGHT_OFF, LIGHT_ON };

struct light {
    int state;
    int id;
};

struct room {
    char *name;
    struct light lights[4];
    int num_lights;
};

struct house {
    struct room rooms[10];
    int num_rooms;
};

static struct house house;

static void init_house() {
    house.num_rooms = 4;
    house.rooms[0].name = "living room";
    house.rooms[0].num_lights = 4;

    int i, j;
    for (i = 0; i < house.num_rooms; i++) {
        for (j = 0; j < house.rooms[i].num_lights; j++) {
            house.rooms[i].lights[j].state = LIGHT_OFF;
            house.rooms[i].lights[j].id = i * 4 + j;
        }
    }
}

static void print_house() {
    int i, j;
    for (i = 0; i < house.num_rooms; i++) {
        printf("%s:\n", house.rooms[i].name);
        for (j = 0; j < house.rooms[i].num_lights; j++) {
            printf("  Light %d: %s\n", house.rooms[i].lights[j].id, house.rooms[i].lights[j].state ? "ON" : "OFF");
        }
    }
}

static void toggle_light(int room, int light) {
    house.rooms[room].lights[light].state = !house.rooms[room].lights[light].state;
}

static void turn_on_all_lights() {
    int i, j;
    for (i = 0; i < house.num_rooms; i++) {
        for (j = 0; j < house.rooms[i].num_lights; j++) {
            house.rooms[i].lights[j].state = LIGHT_ON;
        }
    }
}

static void turn_off_all_lights() {
    int i, j;
    for (i = 0; i < house.num_rooms; i++) {
        for (j = 0; j < house.rooms[i].num_lights; j++) {
            house.rooms[i].lights[j].state = LIGHT_OFF;
        }
    }
}

static void randomize_lights() {
    int i, j;
    for (i = 0; i < house.num_rooms; i++) {
        for (j = 0; j < house.rooms[i].num_lights; j++) {
            house.rooms[i].lights[j].state = rand() % 2;
        }
    }
}

int main() {
    srand(time(NULL));

    init_house();
    print_house();

    toggle_light(0, 1);
    print_house();

    turn_on_all_lights();
    print_house();

    turn_off_all_lights();
    print_house();

    randomize_lights();
    print_house();

    return 0;
}