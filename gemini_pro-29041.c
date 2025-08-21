//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LIGHTS 10

typedef enum {
    LIGHT_OFF,
    LIGHT_ON,
    LIGHT_DIMMED
} light_state;

typedef struct {
    char name[32];
    light_state state;
    int brightness;
} light;

light lights[MAX_LIGHTS];

void init_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        strcpy(lights[i].name, "Light ");
        lights[i].state = LIGHT_OFF;
        lights[i].brightness = 0;
    }
}

void print_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("%s: ", lights[i].name);
        switch (lights[i].state) {
            case LIGHT_OFF:
                printf("Off\n");
                break;
            case LIGHT_ON:
                printf("On\n");
                break;
            case LIGHT_DIMMED:
                printf("Dimmed (%d%%)\n", lights[i].brightness);
                break;
        }
    }
}

void turn_light_on(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = LIGHT_ON;
            printf("%s turned on.\n", lights[i].name);
            return;
        }
    }
    printf("Light not found.\n");
}

void turn_light_off(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = LIGHT_OFF;
            printf("%s turned off.\n", lights[i].name);
            return;
        }
    }
    printf("Light not found.\n");
}

void dim_light(char *name, int brightness) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = LIGHT_DIMMED;
            lights[i].brightness = brightness;
            printf("%s dimmed to %d%%.\n", lights[i].name, brightness);
            return;
        }
    }
    printf("Light not found.\n");
}

int main() {
    init_lights();
    print_lights();

    turn_light_on("Light 1");
    turn_light_off("Light 2");
    dim_light("Light 3", 50);

    print_lights();

    return 0;
}