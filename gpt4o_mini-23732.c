//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: synchronous
#include <stdio.h>
#include <unistd.h> // For sleep function
#include <stdbool.h>

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

typedef struct {
    TrafficLightState currentState;
    int redDuration;    // Duration in seconds
    int greenDuration;  // Duration in seconds
    int yellowDuration; // Duration in seconds
} TrafficLight;

void initTrafficLight(TrafficLight* light, int red, int green, int yellow) {
    light->currentState = RED;
    light->redDuration = red;
    light->greenDuration = green;
    light->yellowDuration = yellow;
}

void displayTrafficLight(TrafficLight* light) {
    switch(light->currentState) {
        case RED:
            printf("Traffic Light is RED\n");
            break;
        case GREEN:
            printf("Traffic Light is GREEN\n");
            break;
        case YELLOW:
            printf("Traffic Light is YELLOW\n");
            break;
    }
}

void changeLight(TrafficLight* light) {
    switch(light->currentState) {
        case RED:
            light->currentState = GREEN;
            sleep(light->greenDuration);
            break;
        case GREEN:
            light->currentState = YELLOW;
            sleep(light->yellowDuration);
            break;
        case YELLOW:
            light->currentState = RED;
            sleep(light->redDuration);
            break;
    }
}

int main() {
    TrafficLight intersectionLight;
    
    // Initialize traffic light with durations (in seconds)
    initTrafficLight(&intersectionLight, 10, 8, 3); // Red: 10s, Green: 8s, Yellow: 3s   

    while (true) {
        displayTrafficLight(&intersectionLight);
        changeLight(&intersectionLight);
    }
    
    return 0;
}