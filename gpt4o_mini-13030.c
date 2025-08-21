//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#define GREEN_LIGHT_TIME 5
#define RED_LIGHT_TIME 5
#define YELLOW_LIGHT_TIME 2

enum TrafficLightState {
    RED,
    GREEN,
    YELLOW,
    OFF
};

volatile sig_atomic_t running = 1;

void handle_signal(int signal) {
    running = 0;
}

void display_light_status(enum TrafficLightState current_state) {
    switch (current_state) {
        case RED:
            printf("RED LIGHT ON\n");
            break;
        case GREEN:
            printf("GREEN LIGHT ON\n");
            break;
        case YELLOW:
            printf("YELLOW LIGHT ON\n");
            break;
        case OFF:
            printf("TRAFFIC LIGHT OFF\n");
            break;
        default:
            printf("UNKNOWN STATE\n");
            break;
    }
}

void change_traffic_light(enum TrafficLightState *state) {
    switch (*state) {
        case RED:
            *state = GREEN;
            break;
        case GREEN:
            *state = YELLOW;
            break;
        case YELLOW:
            *state = RED;
            break;
        default:
            *state = OFF;
            break;
    }
}

void control_traffic_light() {
    enum TrafficLightState current_state = RED;
    int switch_time = 0;

    while (running) {
        display_light_status(current_state);
        switch (current_state) {
            case RED:
                sleep(RED_LIGHT_TIME);
                break;
            case GREEN:
                sleep(GREEN_LIGHT_TIME);
                break;
            case YELLOW:
                sleep(YELLOW_LIGHT_TIME);
                break;
            case OFF:
                sleep(1); // just a cooldown period
                break;
            default:
                break;
        }
        change_traffic_light(&current_state);
        switch_time++;
        
        // For demonstration, let's turn it OFF after a few cycles
        if (switch_time > 15) {
            current_state = OFF;
        }
    }
}

int main() {
    signal(SIGINT, handle_signal); // Capture CTRL+C to exit
    printf("Traffic Light Controller started. Press CTRL+C to stop.\n");
    control_traffic_light();
    printf("Traffic Light Controller stopped.\n");
    return 0;
}