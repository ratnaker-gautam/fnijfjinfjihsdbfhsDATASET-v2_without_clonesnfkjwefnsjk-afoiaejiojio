//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#define GREEN_DURATION 5   // Duration for green light
#define YELLOW_DURATION 2  // Duration for yellow light
#define RED_DURATION 5     // Duration for red light

typedef enum {
    GREEN,
    YELLOW,
    RED
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    bool pedestrian_request;
} TrafficLight;

TrafficLight light;

void change_light(TrafficLightState new_state);
void handle_signal(int signum);
void request_crossing();

int main() {
    // Seed for random number generation
    srand(time(NULL));
    
    // Initialize traffic light
    light.state = RED;
    light.pedestrian_request = false;

    // Set up signal handler for pedestrian request (simulated with Ctrl+C)
    signal(SIGINT, handle_signal);

    while (true) {
        switch (light.state) {
            case GREEN:
                printf("Traffic Light: GREEN - Cars go!\n");
                sleep(GREEN_DURATION);
                change_light(YELLOW);
                break;

            case YELLOW:
                printf("Traffic Light: YELLOW - Cars slow down!\n");
                sleep(YELLOW_DURATION);
                change_light(RED);
                break;

            case RED:
                printf("Traffic Light: RED - Cars stop!\n");
                if (light.pedestrian_request) {
                    printf("Pedestrian request handled. Crossing allowed!\n");
                    sleep(3);  // Allow pedestrians time to cross
                    light.pedestrian_request = false;
                }
                sleep(RED_DURATION);
                change_light(GREEN);
                break;
        }
    }
    return 0;
}

void change_light(TrafficLightState new_state) {
    light.state = new_state;
}

void handle_signal(int signum) {
    if (signum == SIGINT) {
        light.pedestrian_request = true;
        printf("\nPedestrian request received.\n");
    }
}