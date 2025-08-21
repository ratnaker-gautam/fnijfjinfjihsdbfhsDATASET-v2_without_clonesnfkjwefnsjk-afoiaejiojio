//Code Llama-13B DATASET v1.0 Category: Smart home automation ; Style: careful
// smart_home_automation.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10
#define MAX_THERMOSTATS 5
#define MAX_DOORS 3

typedef struct {
    int id;
    char name[50];
    int status; // 0 - off, 1 - on
} Light;

typedef struct {
    int id;
    char name[50];
    int temperature;
} Thermostat;

typedef struct {
    int id;
    char name[50];
    int status; // 0 - closed, 1 - open
} Door;

void print_lights(Light *lights, int num_lights) {
    for (int i = 0; i < num_lights; i++) {
        printf("Light %d: %s\n", lights[i].id, lights[i].name);
    }
}

void print_thermostats(Thermostat *thermostats, int num_thermostats) {
    for (int i = 0; i < num_thermostats; i++) {
        printf("Thermostat %d: %s (%d°C)\n", thermostats[i].id, thermostats[i].name, thermostats[i].temperature);
    }
}

void print_doors(Door *doors, int num_doors) {
    for (int i = 0; i < num_doors; i++) {
        printf("Door %d: %s (%s)\n", doors[i].id, doors[i].name, doors[i].status ? "open" : "closed");
    }
}

int main() {
    Light lights[MAX_LIGHTS] = {
        {1, "Living Room"},
        {2, "Kitchen"},
        {3, "Bedroom"}
    };

    Thermostat thermostats[MAX_THERMOSTATS] = {
        {1, "Living Room", 23},
        {2, "Kitchen", 25},
        {3, "Bedroom", 20}
    };

    Door doors[MAX_DOORS] = {
        {1, "Front Door", 1},
        {2, "Back Door", 0},
        {3, "Garage Door", 0}
    };

    print_lights(lights, MAX_LIGHTS);
    print_thermostats(thermostats, MAX_THERMOSTATS);
    print_doors(doors, MAX_DOORS);

    return 0;
}