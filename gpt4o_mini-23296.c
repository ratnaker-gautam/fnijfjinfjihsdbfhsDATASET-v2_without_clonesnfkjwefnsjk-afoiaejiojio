//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

typedef struct {
    TrafficLightState currentState;
    int duration; // Duration in seconds
} TrafficLight;

void init_traffic_light(TrafficLight *light, TrafficLightState initialState, int duration) {
    light->currentState = initialState;
    light->duration = duration;
}

void print_light_state(const TrafficLight *light) {
    switch (light->currentState) {
        case RED:
            printf("\rTraffic Light: RED   ");
            break;
        case GREEN:
            printf("\rTraffic Light: GREEN ");
            break;
        case YELLOW:
            printf("\rTraffic Light: YELLOW ");
            break;
    }
    fflush(stdout);
}

void change_light_state(TrafficLight *light) {
    switch (light->currentState) {
        case RED:
            light->currentState = GREEN;
            break;
        case GREEN:
            light->currentState = YELLOW;
            break;
        case YELLOW:
            light->currentState = RED;
            break;
    }
}

void signal_handler(int signal) {
    printf("\nTraffic light simulation stopped.\n");
    exit(0);
}

int main() {
    signal(SIGINT, signal_handler);

    TrafficLight trafficLight1, trafficLight2;
    init_traffic_light(&trafficLight1, RED, 10);
    init_traffic_light(&trafficLight2, RED, 10);

    printf("Traffic Light Controller Simulation:\n");

    while (1) {
        // Traffic Light 1: RED -> GREEN -> YELLOW
        print_light_state(&trafficLight1);
        sleep(trafficLight1.duration);
        change_light_state(&trafficLight1);

        // Traffic Light 1 remaining states
        if (trafficLight1.currentState == YELLOW) {
            print_light_state(&trafficLight1);
            sleep(3); // Yellow lasts for 3 seconds
        }

        // Traffic Light 2: RED -> GREEN -> YELLOW
        print_light_state(&trafficLight2);
        sleep(trafficLight2.duration);
        change_light_state(&trafficLight2);

        // Traffic Light 2 remaining states
        if (trafficLight2.currentState == YELLOW) {
            print_light_state(&trafficLight2);
            sleep(3); // Yellow lasts for 3 seconds
        }

        // After Traffic Light 1 green is done, switch to RED on Traffic Light 2
        if (trafficLight1.currentState == GREEN) {
            trafficLight2.currentState = RED; // Traffic Light 2 must stop
            print_light_state(&trafficLight2);
            sleep(trafficLight2.duration); // Duration for red light
        }

        // After Traffic Light 2 green is done, switch to RED on Traffic Light 1
        if (trafficLight2.currentState == GREEN) {
            trafficLight1.currentState = RED; // Traffic Light 1 must stop
            print_light_state(&trafficLight1);
            sleep(trafficLight1.duration); // Duration for red light
        }

        if (trafficLight1.currentState == GREEN) {
            printf("Condition - Traffic Light 1 green is done!\n");
        }
        
        if (trafficLight2.currentState == GREEN) {
            printf("Condition - Traffic Light 2 green is done!\n");
        }
    }

    return 0;
}