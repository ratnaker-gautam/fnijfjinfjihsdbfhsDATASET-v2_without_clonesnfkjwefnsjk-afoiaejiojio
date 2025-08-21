//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: irregular
// **C Smart Home Light Control**

// **#include**s
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// **Defines**
#define LIGHT_COUNT 3

// **Types**
typedef struct {
    char *name;
    uint8_t state;
} light_t;

// **Function Prototypes**
void print_lights(light_t *lights, uint8_t count);
void toggle_light(light_t *light);

// **Main**
int main() {
    // **Create lights**
    light_t lights[LIGHT_COUNT] = {
        {"Kitchen", 0},
        {"Living Room", 0},
        {"Bedroom", 0}
    };

    // **Print lights**
    print_lights(lights, LIGHT_COUNT);

    // **Toggle lights**
    toggle_light(&lights[0]);
    toggle_light(&lights[2]);

    // **Print lights**
    print_lights(lights, LIGHT_COUNT);

    return 0;
}

// **Functions**
void print_lights(light_t *lights, uint8_t count) {
    for (uint8_t i = 0; i < count; i++) {
        printf("Light %s: %s\n", lights[i].name, lights[i].state ? "ON" : "OFF");
    }
}

void toggle_light(light_t *light) {
    light->state = !light->state;
}