//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_LIGHTS 10

typedef struct {
    bool state;
    int brightness;
} Light;

Light lights[MAX_LIGHTS];

void turn_on(int light_num) {
    if (light_num < 0 || light_num >= MAX_LIGHTS) {
        printf("Invalid light number: %d\n", light_num);
        return;
    }
    lights[light_num].state = true;
    printf("Light %d turned on\n", light_num);
}

void turn_off(int light_num) {
    if (light_num < 0 || light_num >= MAX_LIGHTS) {
        printf("Invalid light number: %d\n", light_num);
        return;
    }
    lights[light_num].state = false;
    printf("Light %d turned off\n", light_num);
}

void set_brightness(int light_num, int brightness) {
    if (light_num < 0 || light_num >= MAX_LIGHTS) {
        printf("Invalid light number: %d\n", light_num);
        return;
    }
    if (brightness < 0 || brightness > 100) {
        printf("Invalid brightness: %d\n", brightness);
        return;
    }
    lights[light_num].brightness = brightness;
    printf("Light %d brightness set to %d\n", light_num, brightness);
}

void print_lights() {
    printf("Lights:\n");
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("Light %d: state=%s, brightness=%d\n", i, lights[i].state ? "on" : "off", lights[i].brightness);
    }
}

int main() {
    // Initialize the lights
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].state = false;
        lights[i].brightness = 0;
    }

    // Turn on light 2
    turn_on(2);

    // Set the brightness of light 5 to 50
    set_brightness(5, 50);

    // Turn off light 7
    turn_off(7);

    // Print the state of all lights
    print_lights();

    return 0;
}