//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10 // 10 seconds
#define YELLOW_LIGHT_DURATION 3 // 3 seconds
#define GREEN_LIGHT_DURATION 20 // 20 seconds
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

#define NUM_OF_LIGHTS 4

enum light_state {
    RED,
    YELLOW,
    GREEN
};

void print_light_state(enum light_state state) {
    switch(state) {
        case RED:
            printf("Red Light\n");
            break;
        case YELLOW:
            printf("Yellow Light\n");
            break;
        case GREEN:
            printf("Green Light\n");
            break;
    }
}

void change_light(enum light_state *current_state, enum light_state *next_state) {
    *next_state = (*current_state + 1) % NUM_OF_LIGHTS;
}

int main() {
    srand(time(NULL));

    enum light_state current_state = RED;
    enum light_state next_state = GREEN;

    int light_duration = RED_LIGHT_DURATION;

    while(1) {
        print_light_state(current_state);
        sleep(light_duration);

        change_light(&current_state, &next_state);
        light_duration = light_duration == RED_LIGHT_DURATION? GREEN_LIGHT_DURATION : RED_LIGHT_DURATION;
    }

    return 0;
}