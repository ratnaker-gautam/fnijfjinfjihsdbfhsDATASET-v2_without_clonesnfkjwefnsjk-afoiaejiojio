//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LIGHTS  10
#define MAX_ROOMS   10

typedef enum {
    OFF,
    ON
} light_state_t;

typedef struct {
    char name[20];
    light_state_t state;
} light_t;

typedef struct {
    char name[20];
    light_t lights[MAX_LIGHTS];
    int num_lights;
} room_t;

room_t rooms[MAX_ROOMS];
int num_rooms;

void init_lights() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        strcpy(rooms[i].name, "Room ");
        sprintf(rooms[i].name + strlen(rooms[i].name), "%d", i + 1);
        rooms[i].num_lights = rand() % MAX_LIGHTS;

        for (int j = 0; j < rooms[i].num_lights; j++) {
            strcpy(rooms[i].lights[j].name, "Light ");
            sprintf(rooms[i].lights[j].name + strlen(rooms[i].lights[j].name), "%d", j + 1);
            rooms[i].lights[j].state = rand() % 2;
        }
    }

    num_rooms = MAX_ROOMS;
}

void print_lights() {
    for (int i = 0; i < num_rooms; i++) {
        printf("Room %s:\n", rooms[i].name);
        for (int j = 0; j < rooms[i].num_lights; j++) {
            printf("  %s: %s\n", rooms[i].lights[j].name, rooms[i].lights[j].state == ON ? "ON" : "OFF");
        }
    }
}

void turn_on_light(char *room_name, char *light_name) {
    for (int i = 0; i < num_rooms; i++) {
        if (!strcmp(rooms[i].name, room_name)) {
            for (int j = 0; j < rooms[i].num_lights; j++) {
                if (!strcmp(rooms[i].lights[j].name, light_name)) {
                    rooms[i].lights[j].state = ON;
                    printf("%s in %s turned ON\n", light_name, room_name);
                    return;
                }
            }
        }
    }

    printf("Light %s in room %s not found\n", light_name, room_name);
}

void turn_off_light(char *room_name, char *light_name) {
    for (int i = 0; i < num_rooms; i++) {
        if (!strcmp(rooms[i].name, room_name)) {
            for (int j = 0; j < rooms[i].num_lights; j++) {
                if (!strcmp(rooms[i].lights[j].name, light_name)) {
                    rooms[i].lights[j].state = OFF;
                    printf("%s in %s turned OFF\n", light_name, room_name);
                    return;
                }
            }
        }
    }

    printf("Light %s in room %s not found\n", light_name, room_name);
}

int main() {
    srand(time(NULL));
    init_lights();
    print_lights();

    turn_on_light("Room 2", "Light 3");
    turn_off_light("Room 1", "Light 1");
    print_lights();

    return 0;
}