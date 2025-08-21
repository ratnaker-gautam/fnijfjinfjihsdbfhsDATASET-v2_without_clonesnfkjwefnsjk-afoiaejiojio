//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define MAX_LIGHTS 10
#define LIGHT_ON 1
#define LIGHT_OFF 0

typedef struct {
    char name[64];
    bool is_on;
} Light;

Light lights[MAX_LIGHTS];
int num_lights = 0;

void add_light(char* name) {
    if (num_lights >= MAX_LIGHTS) {
        printf("Error: Maximum number of lights reached.\n");
        return;
    }

    strcpy(lights[num_lights].name, name);
    lights[num_lights].is_on = false;
    num_lights++;
}

void toggle_light(char* name) {
    for (int i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].is_on =!lights[i].is_on;
            printf("%s light toggled.\n", lights[i].name);
            return;
        }
    }

    printf("Light not found.\n");
}

void turn_on_light(char* name) {
    for (int i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].is_on = true;
            printf("%s light turned on.\n", lights[i].name);
            return;
        }
    }

    printf("Light not found.\n");
}

void turn_off_light(char* name) {
    for (int i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].is_on = false;
            printf("%s light turned off.\n", lights[i].name);
            return;
        }
    }

    printf("Light not found.\n");
}

void list_lights() {
    printf("Light list:\n");
    for (int i = 0; i < num_lights; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].is_on? "on" : "off");
    }
}

int main() {
    add_light("Living room");
    add_light("Bedroom");

    toggle_light("Living room");
    toggle_light("Bedroom");

    turn_on_light("Living room");
    turn_off_light("Bedroom");

    list_lights();

    return 0;
}