//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define NUM_LIGHTS 5
#define LIGHT_ON 1
#define LIGHT_OFF 0
#define MAX_BRIGHTNESS 100
#define MIN_BRIGHTNESS 0
#define BRIGHTNESS_STEP 5

typedef struct {
    char name[20];
    int brightness;
    int status;
} Light;

Light lights[NUM_LIGHTS];

void init_lights() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        strcpy(lights[i].name, "Light ");
        lights[i].brightness = 0;
        lights[i].status = LIGHT_OFF;
    }
}

void print_lights() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        printf("%s %d%s %s\n", lights[i].name, lights[i].brightness, lights[i].status? "on" : "off", lights[i].status? "" : " (not initialized)");
    }
}

void set_brightness(int light_index, int brightness) {
    if (light_index >= 0 && light_index < NUM_LIGHTS) {
        lights[light_index].brightness = brightness;
    }
}

void toggle_light(int light_index) {
    if (light_index >= 0 && light_index < NUM_LIGHTS) {
        lights[light_index].status = lights[light_index].status == LIGHT_ON? LIGHT_OFF : LIGHT_ON;
    }
}

void turn_all_lights_on() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i].status = LIGHT_ON;
    }
}

void turn_all_lights_off() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i].status = LIGHT_OFF;
    }
}

int main() {
    init_lights();
    print_lights();

    set_brightness(0, 50);
    set_brightness(1, 75);

    toggle_light(0);
    toggle_light(1);

    print_lights();

    turn_all_lights_on();
    print_lights();

    turn_all_lights_off();
    print_lights();

    return 0;
}