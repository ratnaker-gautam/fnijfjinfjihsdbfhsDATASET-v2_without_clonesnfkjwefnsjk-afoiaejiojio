//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: funny
// A unique C Smart home light control example program in a funny style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_LIGHTS 5
#define MAX_LENGTH 100

struct Light {
    char name[MAX_LENGTH];
    int state;
};

struct Light lights[NUM_LIGHTS] = {
    { "Kitchen", 0 },
    { "Living Room", 0 },
    { "Bedroom", 0 },
    { "Bathroom", 0 },
    { "Garage", 0 }
};

void print_lights() {
    printf("-------------------------------------------\n");
    for (int i = 0; i < NUM_LIGHTS; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].state ? "ON" : "OFF");
    }
    printf("-------------------------------------------\n");
}

void turn_light_on(int index) {
    if (index >= 0 && index < NUM_LIGHTS) {
        lights[index].state = 1;
        printf("%s turned ON\n", lights[index].name);
    }
}

void turn_light_off(int index) {
    if (index >= 0 && index < NUM_LIGHTS) {
        lights[index].state = 0;
        printf("%s turned OFF\n", lights[index].name);
    }
}

void toggle_light(int index) {
    if (index >= 0 && index < NUM_LIGHTS) {
        lights[index].state = !lights[index].state;
        printf("%s turned %s\n", lights[index].name, lights[index].state ? "ON" : "OFF");
    }
}

int main() {
    print_lights();
    turn_light_on(0);
    turn_light_off(2);
    toggle_light(3);
    print_lights();
    return 0;
}