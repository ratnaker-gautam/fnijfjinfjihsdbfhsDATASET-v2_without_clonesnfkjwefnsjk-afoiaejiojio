//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LIGHTS 10
#define LIGHT_ON 1
#define LIGHT_OFF 0

struct light {
    char name[20];
    int state;
};

void print_lights(struct light lights[], int num_lights) {
    printf("Lights:\n");
    for (int i = 0; i < num_lights; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].state == LIGHT_ON? "On" : "Off");
    }
}

void turn_light_on(struct light lights[], int num_lights, char* light_name) {
    for (int i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, light_name) == 0) {
            lights[i].state = LIGHT_ON;
            printf("%s turned on.\n", light_name);
            break;
        }
    }
}

void turn_light_off(struct light lights[], int num_lights, char* light_name) {
    for (int i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, light_name) == 0) {
            lights[i].state = LIGHT_OFF;
            printf("%s turned off.\n", light_name);
            break;
        }
    }
}

void turn_all_lights_on(struct light lights[], int num_lights) {
    for (int i = 0; i < num_lights; i++) {
        lights[i].state = LIGHT_ON;
    }
    printf("All lights turned on.\n");
}

void turn_all_lights_off(struct light lights[], int num_lights) {
    for (int i = 0; i < num_lights; i++) {
        lights[i].state = LIGHT_OFF;
    }
    printf("All lights turned off.\n");
}

int main() {
    struct light lights[MAX_LIGHTS];
    int num_lights = 0;

    // Initialize lights
    for (int i = 0; i < MAX_LIGHTS; i++) {
        strcpy(lights[i].name, "Light");
        sprintf(&lights[i].name[5], "%d", i + 1);
        lights[i].state = LIGHT_OFF;
        num_lights++;
    }

    // Turn lights on and off
    turn_light_on(lights, num_lights, "Light1");
    turn_light_off(lights, num_lights, "Light2");

    // Print lights
    print_lights(lights, num_lights);

    // Turn all lights on and off
    turn_all_lights_on(lights, num_lights);
    turn_all_lights_off(lights, num_lights);

    // Print lights
    print_lights(lights, num_lights);

    return 0;
}