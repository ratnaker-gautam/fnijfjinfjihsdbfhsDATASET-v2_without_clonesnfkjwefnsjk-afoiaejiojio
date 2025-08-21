//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

typedef enum { RED, GREEN, YELLOW } TrafficLightState;

typedef struct {
    TrafficLightState state;
    int duration;
} TrafficLight;

void setSignal(TrafficLight *light) {
    switch (light->state) {
        case RED:
            printf("\nTraffic Light is RED. Stop!\n");
            break;
        case GREEN:
            printf("\nTraffic Light is GREEN. Go!\n");
            break;
        case YELLOW:
            printf("\nTraffic Light is YELLOW. Slow Down!\n");
            break;
    }
}

void changeLight(TrafficLight *light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            light->duration = 5; // Green light duration
            break;
        case GREEN:
            light->state = YELLOW;
            light->duration = 2; // Yellow light duration
            break;
        case YELLOW:
            light->state = RED;
            light->duration = 5; // Red light duration
            break;
    }
}

void handleSignal(int signal) {
    printf("\nTraffic light controller terminated.\n");
    exit(0);
}

int main() {
    signal(SIGINT, handleSignal); // Allow graceful exit with Ctrl+C

    TrafficLight light;
    light.state = RED;
    light.duration = 5; // Initial duration for RED light

    while (1) {
        setSignal(&light);
        sleep(light.duration); // Wait for the duration of the light state
        changeLight(&light); // Change to the next signal
    }

    return 0;
}