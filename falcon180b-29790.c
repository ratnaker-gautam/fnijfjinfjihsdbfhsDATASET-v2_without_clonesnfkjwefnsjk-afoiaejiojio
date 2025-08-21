//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 20
#define TOTAL_LIGHTS 3

enum light_state {
    RED,
    YELLOW,
    GREEN
};

void print_light_state(enum light_state state) {
    switch(state) {
        case RED:
            printf("RED\n");
            break;
        case YELLOW:
            printf("YELLOW\n");
            break;
        case GREEN:
            printf("GREEN\n");
            break;
    }
}

void change_light(enum light_state* current_state, int light_index) {
    if(*current_state == RED) {
        *current_state = YELLOW;
    }
    else if(*current_state == YELLOW) {
        *current_state = GREEN;
    }
    else if(*current_state == GREEN) {
        *current_state = RED;
    }
}

void update_lights(enum light_state* lights, int light_index) {
    enum light_state current_state = lights[light_index];
    print_light_state(current_state);
    time_t now = time(NULL);
    srand(now);
    int duration = rand() % (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION) + 1;
    switch(current_state) {
        case RED:
            if(duration >= RED_LIGHT_DURATION) {
                change_light(&lights[light_index], light_index);
            }
            break;
        case YELLOW:
            if(duration >= YELLOW_LIGHT_DURATION) {
                change_light(&lights[light_index], light_index);
            }
            break;
        case GREEN:
            if(duration >= GREEN_LIGHT_DURATION) {
                change_light(&lights[light_index], light_index);
            }
            break;
    }
}

int main() {
    enum light_state lights[TOTAL_LIGHTS] = {RED, RED, RED};
    int light_index = 0;
    while(1) {
        update_lights(lights, light_index);
        light_index = (light_index + 1) % TOTAL_LIGHTS;
        sleep(1);
    }
    return 0;
}