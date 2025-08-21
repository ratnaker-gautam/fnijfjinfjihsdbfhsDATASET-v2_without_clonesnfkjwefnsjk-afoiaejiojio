//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION_SEC 30
#define YELLOW_LIGHT_DURATION_SEC 5
#define GREEN_LIGHT_DURATION_SEC 30

enum TrafficLightState {
    RED_LIGHT,
    YELLOW_LIGHT,
    GREEN_LIGHT
};

void switch_light(enum TrafficLightState* current_state, enum TrafficLightState next_state) {
    printf("Switching from %d to %d\n", *current_state, next_state);
    *current_state = next_state;
}

void print_light(enum TrafficLightState state) {
    switch(state) {
        case RED_LIGHT:
            printf("Red light\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow light\n");
            break;
        case GREEN_LIGHT:
            printf("Green light\n");
            break;
    }
}

int main() {
    enum TrafficLightState current_state = RED_LIGHT;
    time_t start_time = time(NULL);

    while(1) {
        time_t current_time = time(NULL);
        double elapsed_seconds = difftime(current_time, start_time);

        if(elapsed_seconds >= RED_LIGHT_DURATION_SEC) {
            switch_light(&current_state, YELLOW_LIGHT);
            start_time = current_time;
        } else if(elapsed_seconds >= YELLOW_LIGHT_DURATION_SEC) {
            switch_light(&current_state, GREEN_LIGHT);
            start_time = current_time;
        } else if(elapsed_seconds >= GREEN_LIGHT_DURATION_SEC) {
            switch_light(&current_state, RED_LIGHT);
            start_time = current_time;
        }

        print_light(current_state);
        sleep(1);
    }

    return 0;
}