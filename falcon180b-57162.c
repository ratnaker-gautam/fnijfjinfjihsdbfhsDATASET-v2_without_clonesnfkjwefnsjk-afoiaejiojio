//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define TRUE 1
#define FALSE 0
#define DEBUG 1

#define MAX_STRING_LENGTH 100
#define MAX_SENSOR_NUMBER 10
#define MAX_LIGHT_NUMBER 10

typedef struct {
    char name[MAX_STRING_LENGTH];
    int value;
} sensor_t;

typedef struct {
    char name[MAX_STRING_LENGTH];
    int value;
} light_t;

sensor_t sensors[MAX_SENSOR_NUMBER];
light_t lights[MAX_LIGHT_NUMBER];

int num_sensors = 0;
int num_lights = 0;

void add_sensor(char* name) {
    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].value = 0;
    num_sensors++;
}

void add_light(char* name) {
    strcpy(lights[num_lights].name, name);
    lights[num_lights].value = 0;
    num_lights++;
}

int get_sensor_value(char* name) {
    int i;
    for (i = 0; i < num_sensors; i++) {
        if (strcmp(sensors[i].name, name) == 0) {
            return sensors[i].value;
        }
    }
    return -1;
}

void set_light_value(char* name, int value) {
    int i;
    for (i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].value = value;
            break;
        }
    }
}

int main() {
    add_sensor("Living Room Motion Sensor");
    add_sensor("Kitchen Motion Sensor");
    add_light("Living Room Light");
    add_light("Kitchen Light");

    while (TRUE) {
        int living_room_motion_sensor_value = get_sensor_value("Living Room Motion Sensor");
        int kitchen_motion_sensor_value = get_sensor_value("Kitchen Motion Sensor");

        if (living_room_motion_sensor_value == 1 || kitchen_motion_sensor_value == 1) {
            set_light_value("Living Room Light", 1);
            set_light_value("Kitchen Light", 1);
        } else {
            set_light_value("Living Room Light", 0);
            set_light_value("Kitchen Light", 0);
        }

        usleep(100000);
    }

    return 0;
}