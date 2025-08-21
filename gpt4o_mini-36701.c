//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define RED_DURATION 10
#define YELLOW_DURATION 3
#define GREEN_DURATION 10

enum State { RED, YELLOW, GREEN };
volatile enum State current_state = RED;
volatile sig_atomic_t stop_program = false;

void handle_signal(int signal) {
    stop_program = true;
}

void display_light(enum State state) {
    switch(state) {
        case RED:
            printf("\n=== RED LIGHT ===\n");
            printf("STOP! The light is red.\n");
            break;
        case YELLOW:
            printf("\n=== YELLOW LIGHT ===\n");
            printf("GET READY! The light is yellow.\n");
            break;
        case GREEN:
            printf("\n=== GREEN LIGHT ===\n");
            printf("GO! The light is green.\n");
            break;
    }
}

void change_light() {
    while (!stop_program) {
        display_light(current_state);
        switch (current_state) {
            case RED:
                sleep(RED_DURATION);
                current_state = GREEN;
                break;
            case YELLOW:
                sleep(YELLOW_DURATION);
                current_state = RED;
                break;
            case GREEN:
                sleep(GREEN_DURATION);
                current_state = YELLOW;
                break;
        }
    }
}

void run_traffic_light_controller() {
    printf("Traffic Light Controller Started...\n");
    
    // Initially set state
    current_state = RED;

    // Start the light change process
    change_light();
    
    printf("Traffic Light Controller Stopped.\n");
}

int main() {
    // Register signal handler for graceful exit
    signal(SIGINT, handle_signal);

    // Run the traffic light controller
    run_traffic_light_controller();

    return 0;
}