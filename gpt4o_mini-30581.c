//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: automated
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <stdbool.h>

#define RED_DURATION 7
#define GREEN_DURATION 5
#define YELLOW_DURATION 2

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

volatile sig_atomic_t stop = 0;

void handle_signal(int signal) {
    stop = 1;
}

void display_traffic_light(TrafficLightState state) {
    switch(state) {
        case RED:
            printf("Traffic Light: RED\n");
            break;
        case GREEN:
            printf("Traffic Light: GREEN\n");
            break;
        case YELLOW:
            printf("Traffic Light: YELLOW\n");
            break;
    }
    fflush(stdout);
}

void traffic_light_controller() {
    TrafficLightState current_state = RED;

    while (!stop) {
        switch(current_state) {
            case RED:
                display_traffic_light(RED);
                sleep(RED_DURATION);
                current_state = GREEN;
                break;
                
            case GREEN:
                display_traffic_light(GREEN);
                sleep(GREEN_DURATION);
                current_state = YELLOW;
                break;
                
            case YELLOW:
                display_traffic_light(YELLOW);
                sleep(YELLOW_DURATION);
                current_state = RED;
                break;
        }
    }

    printf("Traffic light controller stopped.\n");
}

int main() {
    signal(SIGINT, handle_signal);
    printf("Starting Traffic Light Controller\n");
    
    traffic_light_controller();
    
    return 0;
}