//MISTRAL-7B DATASET v1.0 Category: Smart home light control ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_LIGHTS 10

typedef struct {
    int id;
    char name[30];
    bool power_on;
    int brightness;
    int color_r;
    int color_g;
    int color_b;
} Light;

void print_light(Light light) {
    printf("Light %d: %s, Power: %s, Brightness: %d, Color: R(%d) G(%d) B(%d)\n",
        light.id, light.name, light_on(light) ? "On" : "Off", light.brightness,
        light.color_r, light.color_g, light.color_b);
}

void light_on(Light *light) {
    light->power_on = true;
}

void light_off(Light *light) {
    light->power_on = false;
}

void light_set_brightness(Light *light, int brightness) {
    light->brightness = brightness;
}

void light_set_color(Light *light, int r, int g, int b) {
    light->color_r = r;
    light->color_g = g;
    light->color_b = b;
}

int main() {
    Light lights[MAX_LIGHTS];

    for (int i = 0; i < MAX_LIGHTS; i++) {
        sprintf(lights[i].name, "Light %d", i + 1);
        light_off(&lights[i]);
    }

    // Configure some lights
    light_on(&lights[0]);
    light_set_brightness(&lights[1], 50);
    light_set_color(&lights[2], 255, 0, 0);

    // Print initial configuration
    for (int i = 0; i < MAX_LIGHTS; i++) {
        print_light(lights[i]);
    }

    // Control some lights
    light_on(&lights[3]);
    light_set_brightness(&lights[4], 100);
    light_set_color(&lights[5], 0, 255, 0);

    // Print updated configuration
    for (int i = 0; i < MAX_LIGHTS; i++) {
        print_light(lights[i]);
    }

    return 0;
}