//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum {
    RED,
    GREEN,
    YELLOW,
    OFF
} LightState;

typedef struct {
    LightState state;
    int duration; // Duration in seconds for each light
} TrafficLight;

void initialize(TrafficLight *light) {
    light->state = RED;
    light->duration = 10; // Default duration for red light
}

void displayLightState(TrafficLight *light) {
    switch (light->state) {
        case RED:
            printf("\n\t🟥 RED LIGHT: Stop!\n");
            break;
        case GREEN:
            printf("\n\t🟩 GREEN LIGHT: Go!\n");
            break;
        case YELLOW:
            printf("\n\t🟨 YELLOW LIGHT: Caution!\n");
            break;
        case OFF:
            printf("\n\t⬜ LIGHT OFF: No signal!\n");
            break;
        default:
            printf("\n\t⚠️ Unknown State!\n");
    }
}

void changeLightState(TrafficLight *light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            light->duration = 10;  // Green light for 10 seconds
            break;
        case GREEN:
            light->state = YELLOW;
            light->duration = 3;   // Yellow light for 3 seconds
            break;
        case YELLOW:
            light->state = RED;
            light->duration = 10;  // Red light for 10 seconds
            break;
        default:
            light->state = OFF;    // Turn off if unknown state
            light->duration = 0;
    }
}

void runTrafficLight(TrafficLight *light) {
    while (1) {
        displayLightState(light);
        sleep(light->duration);
        changeLightState(light);
    }
}

void displayInstructions() {
    printf("----- Traffic Light Controller -----\n");
    printf("Press Ctrl+C to stop the program.\n");
    printf("This traffic light will cycle through RED, GREEN, and YELLOW.\n");
}

int main() {
    TrafficLight light;
    initialize(&light);
    displayInstructions();
    
    runTrafficLight(&light);

    return 0;
}