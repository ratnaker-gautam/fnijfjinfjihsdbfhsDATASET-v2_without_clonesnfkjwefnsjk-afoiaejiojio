//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_DEVICES 10
#define MAX_COMMANDS 10
#define MAX_SENSORS 10
#define MAX_RULES 10

typedef struct {
    char name[20];
    int state;
} Device;

typedef struct {
    char name[20];
    int value;
} Sensor;

typedef struct {
    char condition[50];
    char action[50];
} Rule;

int num_rooms, num_devices, num_sensors, num_rules;

void init() {
    num_rooms = 0;
    num_devices = 0;
    num_sensors = 0;
    num_rules = 0;
}

void create_room(char *name) {
    printf("Creating room %s...\n", name);
}

void create_device(char *name) {
    printf("Creating device %s...\n", name);
}

void create_sensor(char *name) {
    printf("Creating sensor %s...\n", name);
}

void create_rule(char *condition, char *action) {
    printf("Creating rule: %s -> %s\n", condition, action);
}

int main() {
    init();

    create_room("Living Room");
    create_room("Kitchen");
    create_room("Bedroom");

    create_device("TV");
    create_device("Lights");
    create_device("Fan");

    create_sensor("Temperature Sensor");
    create_sensor("Humidity Sensor");

    create_rule("If Temperature Sensor > 25", "Turn on Fan");
    create_rule("If Humidity Sensor > 50", "Turn on Air Conditioner");

    return 0;
}