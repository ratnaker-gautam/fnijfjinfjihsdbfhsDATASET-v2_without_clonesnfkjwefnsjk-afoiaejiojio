//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum {RED, GREEN, YELLOW} LightColor;

typedef struct {
    LightColor color;
    int duration;
} TrafficLight;

void displayLight(TrafficLight *light) {
    switch(light->color) {
        case RED:
            printf("\n===================\n");
            printf("      RED LIGHT    \n");
            printf("===================\n");
            break;
        case GREEN:
            printf("\n===================\n");
            printf("     GREEN LIGHT   \n");
            printf("===================\n");
            break;
        case YELLOW:
            printf("\n===================\n");
            printf("   YELLOW LIGHT    \n");
            printf("===================\n");
            break;
    }
}

void changeLight(TrafficLight *light) {
    if (light->color == RED) {
        light->color = GREEN;
        light->duration = 5; // green for 5 seconds
    } else if (light->color == GREEN) {
        light->color = YELLOW;
        light->duration = 2; // yellow for 2 seconds
    } else if (light->color == YELLOW) {
        light->color = RED;
        light->duration = 5; // red for 5 seconds
    }
}

void runTrafficLightController() {
    TrafficLight light;
    light.color = RED;
    light.duration = 5; // Start with red light

    while (1) {
        displayLight(&light);
        sleep(light.duration);
        changeLight(&light);
    }
}

int main() {
    printf("Traffic Light Controller Simulation\n");
    printf("Press Ctrl+C to stop the simulation.\n");
    
    runTrafficLightController();
    
    return 0;
}