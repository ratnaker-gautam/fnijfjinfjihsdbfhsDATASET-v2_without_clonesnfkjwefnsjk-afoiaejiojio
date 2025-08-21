//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: excited
// Welcome to the Smart Home Light Control Extravaganza!

#include <stdio.h>
#include <stdbool.h>

// Light commands
enum LightCommand {
    TURN_ON,
    TURN_OFF,
    TOGGLE
};

// Light states
enum LightState {
    ON,
    OFF
};

// Our magical smart home light
struct SmartLight {
    char *name;
    enum LightState state;
};

// Let's declare some awesome lights!
struct SmartLight kitchenLight = {"Kitchen Light", OFF};
struct SmartLight livingRoomLight = {"Living Room Light", OFF};
struct SmartLight bedroomLight = {"Bedroom Light", OFF};

// The brain of our smart home
void lightControlCenter(struct SmartLight *light, enum LightCommand command) {
    switch (command) {
        case TURN_ON:
            printf("Flick! %s is now shining like a star!\n", light->name);
            light->state = ON;
            break;
        case TURN_OFF:
            printf("Shhh... %s is now resting in darkness.\n", light->name);
            light->state = OFF;
            break;
        case TOGGLE:
            printf("Abracadabra! %s has flipped its state!\n", light->name);
            light->state = (light->state == ON) ? OFF : ON;
            break;
        default:
            printf("Oops! That's not a valid light command! Try again, my friend.\n");
    }
}

int main(void) {
    // Get ready for the light show!
    printf("Welcome to the Smart Home Light Control Extravaganza!\n");
    printf("Prepare to be dazzled by our incredible lights!\n\n");

    // Let's turn on the kitchen light with panache!
    lightControlCenter(&kitchenLight, TURN_ON);

    // We're feeling cozy, let's dim the living room light.
    lightControlCenter(&livingRoomLight, TURN_OFF);

    // Surprise! Time for a bedroom light dance!
    lightControlCenter(&bedroomLight, TOGGLE);

    // Hooray! Our smart lights are dancing to our commands!
    printf("\nMay your home be filled with the glow of infinite possibilities!\n");

    return 0;
}