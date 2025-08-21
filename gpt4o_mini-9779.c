//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define RED_DURATION 5
#define GREEN_DURATION 5
#define YELLOW_DURATION 2

typedef enum {
    RED,
    GREEN,
    YELLOW,
    OFF
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    int duration;
} TrafficLight;

volatile sig_atomic_t keepRunning = 1;

void handle_sigint(int sig) {
    keepRunning = 0;
}

void setup_signals() {
    struct sigaction sa;
    sa.sa_handler = handle_sigint;
    sa.sa_flags = 0; 
    sigemptyset(&sa.sa_mask);
    
    sigaction(SIGINT, &sa, NULL);
}

void print_traffic_light_state(TrafficLight light) {
    switch (light.state) {
        case RED:
            printf("Traffic Light: RED\n");
            break;
        case GREEN:
            printf("Traffic Light: GREEN\n");
            break;
        case YELLOW:
            printf("Traffic Light: YELLOW\n");
            break;
        case OFF:
            printf("Traffic Light: OFF\n");
            break;
    }
}

void change_light(TrafficLight* light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            light->duration = GREEN_DURATION;
            break;
        case GREEN:
            light->state = YELLOW;
            light->duration = YELLOW_DURATION;
            break;
        case YELLOW:
            light->state = RED;
            light->duration = RED_DURATION;
            break;
        case OFF:
            light->state = RED;
            light->duration = RED_DURATION;
            break;
    }
}

void run_traffic_light_controller() {
    TrafficLight trafficLight;
    trafficLight.state = RED;
    trafficLight.duration = RED_DURATION;

    while (keepRunning) {
        print_traffic_light_state(trafficLight);
        for (int i = 0; i < trafficLight.duration; i++) {
            if (!keepRunning) break;
            sleep(1);
        }
        change_light(&trafficLight);
    }

    printf("Traffic light controller shutting down...\n");
}

int main() {
    setup_signals();
    printf("Starting Traffic Light Controller...\n");
    
    run_traffic_light_controller();
    
    printf("Traffic Light Controller stopped.\n");
    return 0;
}