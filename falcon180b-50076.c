//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LIGHTS 10

typedef struct {
    char name[20];
    bool state;
} light_t;

light_t lights[MAX_LIGHTS];

void set_light_state(int index, bool state) {
    lights[index].state = state;
}

void turn_on_light(int index) {
    set_light_state(index, true);
    printf("Light %s turned on.\n", lights[index].name);
}

void turn_off_light(int index) {
    set_light_state(index, false);
    printf("Light %s turned off.\n", lights[index].name);
}

void toggle_light(int index) {
    lights[index].state =!lights[index].state;
    if (lights[index].state) {
        printf("Light %s turned on.\n", lights[index].name);
    } else {
        printf("Light %s turned off.\n", lights[index].name);
    }
}

void set_light_name(int index, char *name) {
    strcpy(lights[index].name, name);
}

int main() {
    // Initialize lights
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].state = false;
        sprintf(lights[i].name, "Light %d", i+1);
    }

    // Example usage
    set_light_name(0, "Living Room");
    turn_on_light(0);
    toggle_light(0);
    turn_off_light(0);

    return 0;
}