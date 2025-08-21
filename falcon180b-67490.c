//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of lights
#define MAX_LIGHTS 10

// Define the structure for a light
typedef struct {
    char name[20];
    int brightness;
    int color_temperature;
} Light;

// Define the array of lights
Light lights[MAX_LIGHTS];

// Define the function to turn on a light
void turn_on_light(int index) {
    printf("Turning on light %s...\n", lights[index].name);
}

// Define the function to turn off a light
void turn_off_light(int index) {
    printf("Turning off light %s...\n", lights[index].name);
}

// Define the function to adjust the brightness of a light
void adjust_brightness(int index, int delta) {
    lights[index].brightness += delta;
    if (lights[index].brightness < 0) {
        lights[index].brightness = 0;
    } else if (lights[index].brightness > 100) {
        lights[index].brightness = 100;
    }
    printf("Adjusting brightness of light %s to %d...\n", lights[index].name, lights[index].brightness);
}

// Define the function to adjust the color temperature of a light
void adjust_color_temperature(int index, int delta) {
    lights[index].color_temperature += delta;
    if (lights[index].color_temperature < 0) {
        lights[index].color_temperature = 0;
    } else if (lights[index].color_temperature > 100) {
        lights[index].color_temperature = 100;
    }
    printf("Adjusting color temperature of light %s to %d...\n", lights[index].name, lights[index].color_temperature);
}

// Define the main function to control the lights
int main() {
    // Initialize the lights
    for (int i = 0; i < MAX_LIGHTS; i++) {
        strcpy(lights[i].name, "Light ");
        sprintf(lights[i].name + 5, "%d", i + 1);
        lights[i].brightness = 50;
        lights[i].color_temperature = 50;
    }

    // Example usage
    turn_on_light(0);
    adjust_brightness(0, 25);
    adjust_color_temperature(0, 25);
    turn_off_light(0);

    return 0;
}