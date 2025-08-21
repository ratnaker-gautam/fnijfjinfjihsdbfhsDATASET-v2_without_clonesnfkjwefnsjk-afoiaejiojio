//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

#define LIGHT_INTERVAL 5 // In seconds
#define PEDESTRIAN_INTERVAL 20 // In seconds

#define NUM_LIGHTS 4

typedef enum {
    STOPPED = 0,
    RUNNING = 1
} TrafficLightState;

typedef struct {
    int state;
    int countdown;
} TrafficLight;

TrafficLight lights[NUM_LIGHTS];

void init_lights() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i].state = STOPPED;
        lights[i].countdown = 0;
    }
}

void update_lights() {
    time_t current_time = time(NULL);
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (lights[i].state == RUNNING) {
            if (lights[i].countdown > 0) {
                lights[i].countdown--;
            } else {
                if (i == PEDESTRIAN_LIGHT) {
                    lights[i].state = STOPPED;
                    lights[i].countdown = PEDESTRIAN_INTERVAL;
                } else if (i == GREEN_LIGHT) {
                    lights[i].state = STOPPED;
                    lights[i].countdown = LIGHT_INTERVAL;
                } else if (i == RED_LIGHT) {
                    lights[i].state = RUNNING;
                    lights[i].countdown = LIGHT_INTERVAL;
                } else {
                    lights[i].state = STOPPED;
                    lights[i].countdown = LIGHT_INTERVAL;
                }
            }
        }
    }
}

void print_lights() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (lights[i].state == RUNNING) {
            printf("Light %d is on\n", i);
        } else {
            printf("Light %d is off\n", i);
        }
    }
}

int main() {
    init_lights();
    while (1) {
        update_lights();
        print_lights();
        sleep(1);
    }
    return 0;
}