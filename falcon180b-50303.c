//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LIGHTS 10
#define MAX_LIGHT_NAME_LENGTH 20
#define MAX_LIGHT_STATE_LENGTH 10
#define MAX_COMMAND_LENGTH 50

typedef struct {
    char name[MAX_LIGHT_NAME_LENGTH];
    int state;
} Light;

Light lights[MAX_LIGHTS];
int num_lights = 0;

void add_light(char* name, int state) {
    if (num_lights >= MAX_LIGHTS) {
        printf("Error: Maximum number of lights reached.\n");
        return;
    }
    strcpy(lights[num_lights].name, name);
    lights[num_lights].state = state;
    num_lights++;
}

void set_light_state(int index, int state) {
    if (index < 0 || index >= num_lights) {
        printf("Error: Invalid light index.\n");
        return;
    }
    lights[index].state = state;
}

void toggle_light_state(int index) {
    if (index < 0 || index >= num_lights) {
        printf("Error: Invalid light index.\n");
        return;
    }
    lights[index].state ^= 1;
}

void print_light_states() {
    for (int i = 0; i < num_lights; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].state? "On" : "Off");
    }
}

int main() {
    add_light("Living Room", 0);
    add_light("Kitchen", 1);
    add_light("Bedroom", 0);

    print_light_states();

    set_light_state(1, 0);
    print_light_states();

    toggle_light_state(2);
    print_light_states();

    return 0;
}