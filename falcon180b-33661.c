//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TRUE 1
#define FALSE 0
#define MAX_LIGHTS 10
#define MAX_LIGHT_NAME_LENGTH 20

typedef struct {
    char name[MAX_LIGHT_NAME_LENGTH];
    int on;
    int brightness;
} Light;

Light lights[MAX_LIGHTS];
int num_lights;

void init_lights() {
    num_lights = 0;
}

void add_light(char* name) {
    if (num_lights >= MAX_LIGHTS) {
        printf("Error: Maximum number of lights reached.\n");
        return;
    }

    strcpy(lights[num_lights].name, name);
    lights[num_lights].on = FALSE;
    lights[num_lights].brightness = 0;

    num_lights++;
}

int find_light_index(char* name) {
    for (int i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

void turn_on_light(char* name) {
    int index = find_light_index(name);

    if (index == -1) {
        printf("Error: Light not found.\n");
        return;
    }

    lights[index].on = TRUE;
}

void turn_off_light(char* name) {
    int index = find_light_index(name);

    if (index == -1) {
        printf("Error: Light not found.\n");
        return;
    }

    lights[index].on = FALSE;
}

void set_brightness(char* name, int brightness) {
    int index = find_light_index(name);

    if (index == -1) {
        printf("Error: Light not found.\n");
        return;
    }

    lights[index].brightness = brightness;
}

void print_light_status(char* name) {
    int index = find_light_index(name);

    if (index == -1) {
        printf("Error: Light not found.\n");
        return;
    }

    printf("Light '%s' is %s with brightness %d.\n", lights[index].name, lights[index].on? "on" : "off", lights[index].brightness);
}

int main() {
    init_lights();

    add_light("Living Room Lamp");
    add_light("Kitchen Light");

    turn_on_light("Living Room Lamp");
    set_brightness("Kitchen Light", 50);

    print_light_status("Living Room Lamp");
    print_light_status("Kitchen Light");

    return 0;
}