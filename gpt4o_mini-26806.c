//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    int duration; // duration in seconds
} TrafficLight;

TrafficLight trafficLight;
bool running = true;

void handle_signal(int signal) {
    if (signal == SIGINT) {
        running = false;
    }
}

void change_light(TrafficLight *light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            light->duration = 60; // Green for 60 seconds
            printf("\nTraffic Light: GREEN\n");
            break;
        case GREEN:
            light->state = YELLOW;
            light->duration = 5; // Yellow for 5 seconds
            printf("Traffic Light: YELLOW\n");
            break;
        case YELLOW:
            light->state = RED;
            light->duration = 50; // Red for 50 seconds
            printf("Traffic Light: RED\n");
            break;
    }
}

void display_light(TrafficLight *light) {
    int count = light->duration;
    while (count > 0 && running) {
        sleep(1);
        printf("\rTime remaining: %d seconds ", count);
        fflush(stdout);
        count--;
    }
}

int main() {
    signal(SIGINT, handle_signal);
    
    trafficLight.state = RED;
    trafficLight.duration = 50; // Red for 50 seconds
    
    printf("Traffic Light Controller\n");
    printf("Press Ctrl+C to stop the program.\n\n");
    
    while (running) {
        display_light(&trafficLight);
        change_light(&trafficLight);
    }
    
    printf("\nTraffic Light Controller stopped.\n");
    return 0;
}