//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_COMMAND_SIZE 100
#define MAX_LIGHTS 10

enum light_state {
    OFF = 0,
    ON = 1,
    UNKNOWN = 2
};

struct light {
    char name[20];
    enum light_state state;
};

int num_lights = 0;
struct light lights[MAX_LIGHTS];

void add_light(char *name) {
    if (num_lights >= MAX_LIGHTS) {
        printf("Error: Too many lights. Maximum is %d.\n", MAX_LIGHTS);
        return;
    }
    strcpy(lights[num_lights].name, name);
    lights[num_lights].state = OFF;
    num_lights++;
}

void set_light_state(char *name, enum light_state state) {
    for (int i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = state;
            printf("Light %s set to %s.\n", name, state == ON? "on" : "off");
            return;
        }
    }
    printf("Error: Light %s not found.\n", name);
}

void toggle_light_state(char *name) {
    for (int i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = lights[i].state == ON? OFF : ON;
            printf("Light %s toggled to %s.\n", name, lights[i].state == ON? "on" : "off");
            return;
        }
    }
    printf("Error: Light %s not found.\n", name);
}

void print_light_states() {
    printf("Light states:\n");
    for (int i = 0; i < num_lights; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].state == ON? "on" : "off");
    }
}

int main() {
    add_light("Living room");
    add_light("Bedroom");
    set_light_state("Living room", ON);
    toggle_light_state("Bedroom");
    print_light_states();
    return 0;
}