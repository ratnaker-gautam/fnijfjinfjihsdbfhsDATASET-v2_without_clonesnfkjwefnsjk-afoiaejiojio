//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

// Struct to hold the state of each traffic light
typedef struct {
    int state;
    int duration;
    time_t start_time;
} TrafficLight;

// Function prototypes
void init_traffic_lights(TrafficLight lights[]);
void change_traffic_light(TrafficLight* light, int new_state);
void update_traffic_lights(TrafficLight lights[]);

int main() {
    TrafficLight lights[5]; // Four traffic lights and one pedestrian light

    init_traffic_lights(lights);

    while (1) {
        update_traffic_lights(lights);
        sleep(1);
    }

    return 0;
}

void init_traffic_lights(TrafficLight lights[]) {
    int i;

    for (i = 0; i < 5; i++) {
        lights[i].state = RED_LIGHT;
        lights[i].duration = 30; // In seconds
    }
}

void change_traffic_light(TrafficLight* light, int new_state) {
    light->state = new_state;
    light->start_time = time(NULL);
}

void update_traffic_lights(TrafficLight lights[]) {
    int i;
    time_t current_time = time(NULL);

    for (i = 0; i < 5; i++) {
        if (lights[i].state == RED_LIGHT) {
            if (difftime(current_time, lights[i].start_time) >= lights[i].duration) {
                change_traffic_light(&lights[i], YELLOW_LIGHT);
            }
        } else if (lights[i].state == YELLOW_LIGHT) {
            if (difftime(current_time, lights[i].start_time) >= lights[i].duration) {
                change_traffic_light(&lights[i], GREEN_LIGHT);
            }
        } else if (lights[i].state == GREEN_LIGHT) {
            if (difftime(current_time, lights[i].start_time) >= lights[i].duration) {
                change_traffic_light(&lights[i], RED_LIGHT);
            }
        } else if (lights[i].state == PEDESTRIAN_LIGHT) {
            if (difftime(current_time, lights[i].start_time) >= lights[i].duration) {
                change_traffic_light(&lights[i], RED_LIGHT);
            }
        }
    }
}