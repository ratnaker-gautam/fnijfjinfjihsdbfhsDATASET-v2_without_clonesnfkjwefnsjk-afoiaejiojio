//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: lively
// Smart Home Light Control Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the light bulb state
enum light_state {
    ON,
    OFF
};

// Define the light bulb structure
struct light_bulb {
    int id;
    enum light_state state;
};

// Define the light bulb array
struct light_bulb light_bulbs[10];

// Define the light bulb control function
void light_control(int id, enum light_state state) {
    light_bulbs[id].state = state;
    printf("Light bulb %d is now %s\n", id, (state == ON) ? "ON" : "OFF");
}

// Define the main function
int main() {
    // Initialize the light bulbs
    for (int i = 0; i < 10; i++) {
        light_bulbs[i].id = i;
        light_bulbs[i].state = OFF;
    }

    // Turn on the first light bulb
    light_control(0, ON);

    // Turn off the first light bulb
    light_control(0, OFF);

    // Turn on the second light bulb
    light_control(1, ON);

    // Turn off the second light bulb
    light_control(1, OFF);

    // Turn on the third light bulb
    light_control(2, ON);

    // Turn off the third light bulb
    light_control(2, OFF);

    // Print the final light bulb state
    for (int i = 0; i < 10; i++) {
        printf("Light bulb %d is %s\n", light_bulbs[i].id, (light_bulbs[i].state == ON) ? "ON" : "OFF");
    }

    return 0;
}