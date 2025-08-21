//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define LIGHT_ON 1
#define LIGHT_OFF 0
#define MAX_LIGHTS 10

typedef struct {
    int id;
    bool state;
    int brightness;
    int color;
} Light;

Light lights[MAX_LIGHTS];

void init_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i;
        lights[i].state = LIGHT_OFF;
        lights[i].brightness = 0;
        lights[i].color = 0;
    }
}

void turn_on_light(int id) {
    if (id >= 0 && id < MAX_LIGHTS) {
        lights[id].state = LIGHT_ON;
    }
}

void turn_off_light(int id) {
    if (id >= 0 && id < MAX_LIGHTS) {
        lights[id].state = LIGHT_OFF;
    }
}

void adjust_light_brightness(int id, int brightness) {
    if (id >= 0 && id < MAX_LIGHTS) {
        lights[id].brightness = brightness;
    }
}

void adjust_light_color(int id, int color) {
    if (id >= 0 && id < MAX_LIGHTS) {
        lights[id].color = color;
    }
}

void print_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("Light %d: %s, brightness: %d, color: %d\n", lights[i].id, lights[i].state ? "ON" : "OFF", lights[i].brightness, lights[i].color);
    }
}

int main() {
    init_lights();

    turn_on_light(0);
    adjust_light_brightness(0, 50);
    adjust_light_color(0, 100);

    turn_on_light(1);
    adjust_light_brightness(1, 75);
    adjust_light_color(1, 200);

    print_lights();

    return 0;
}