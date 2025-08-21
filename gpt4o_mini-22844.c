//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightState;

typedef struct {
    TrafficLightState state;
} TrafficLight;

void printTrafficLightState(TrafficLight light, const char* direction) {
    switch (light.state) {
        case RED:
            printf("%s: RED\n", direction);
            break;
        case YELLOW:
            printf("%s: YELLOW\n", direction);
            break;
        case GREEN:
            printf("%s: GREEN\n", direction);
            break;
    }
}

void cycleTrafficLights(TrafficLight* north, TrafficLight* south, TrafficLight* east, TrafficLight* west) {
    while (1) {
        // North/South GREEN, East/West RED
        north->state = GREEN;
        south->state = GREEN;
        east->state = RED;
        west->state = RED;
        
        // Print states
        printTrafficLightState(*north, "North");
        printTrafficLightState(*south, "South");
        printTrafficLightState(*east, "East");
        printTrafficLightState(*west, "West");
        sleep(10); // 10 seconds 

        // North/South YELLOW, East/West RED
        north->state = YELLOW;
        south->state = YELLOW;
        
        printTrafficLightState(*north, "North");
        printTrafficLightState(*south, "South");
        printTrafficLightState(*east, "East");
        printTrafficLightState(*west, "West");
        sleep(3); // 3 seconds 

        // East/West GREEN, North/South RED
        north->state = RED;
        south->state = RED;
        east->state = GREEN;
        west->state = GREEN;
        
        printTrafficLightState(*north, "North");
        printTrafficLightState(*south, "South");
        printTrafficLightState(*east, "East");
        printTrafficLightState(*west, "West");
        sleep(10); // 10 seconds 

        // East/West YELLOW, North/South RED
        east->state = YELLOW;
        west->state = YELLOW;
        
        printTrafficLightState(*north, "North");
        printTrafficLightState(*south, "South");
        printTrafficLightState(*east, "East");
        printTrafficLightState(*west, "West");
        sleep(3); // 3 seconds 
    }
}

int main() {
    TrafficLight north = {RED};
    TrafficLight south = {RED};
    TrafficLight east = {RED};
    TrafficLight west = {RED};
    
    printf("Starting Traffic Light Controller...\n");
    cycleTrafficLights(&north, &south, &east, &west);

    return 0;
}