//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define NUM_LIGHTS 4

#define LIGHT_DURATION 10
#define PEDESTRIAN_DURATION 30
#define RED_YELLOW_GAP 2

int light_state[NUM_LIGHTS];
int light_duration[NUM_LIGHTS];
int pedestrian_duration;
int current_light;

void set_light(int light, int duration) {
    light_state[light] = duration;
    light_duration[light] = duration;
}

void set_pedestrian_light(int duration) {
    pedestrian_duration = duration;
}

void update_lights() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (light_state[i] > 0) {
            light_state[i]--;
        } else {
            light_state[i] = light_duration[i];
        }
    }

    if (pedestrian_duration > 0) {
        pedestrian_duration--;
    } else {
        pedestrian_duration = PEDESTRIAN_DURATION;
    }
}

void change_light() {
    int next_light = (current_light + 1) % NUM_LIGHTS;
    set_light(next_light, LIGHT_DURATION);
    current_light = next_light;
}

void pedestrian_crossing() {
    set_light(GREEN_LIGHT, LIGHT_DURATION);
    set_light(YELLOW_LIGHT, LIGHT_DURATION);
    set_light(RED_LIGHT, LIGHT_DURATION);
    set_pedestrian_light(PEDESTRIAN_DURATION);
    current_light = PEDESTRIAN_LIGHT;
}

void main() {
    srand(time(NULL));

    set_light(GREEN_LIGHT, LIGHT_DURATION);
    set_light(YELLOW_LIGHT, LIGHT_DURATION);
    set_light(RED_LIGHT, LIGHT_DURATION);
    set_pedestrian_light(PEDESTRIAN_DURATION);

    int random_light = rand() % NUM_LIGHTS;
    set_light(random_light, LIGHT_DURATION);
    current_light = random_light;

    while (1) {
        update_lights();
        printf("Current light: %s\n", light_state[current_light] == LIGHT_DURATION? "Green" :
                light_state[current_light] == YELLOW_LIGHT? "Yellow" : "Red");

        if (light_state[current_light] == 0) {
            change_light();
        }

        if (light_state[current_light] == RED_LIGHT && light_state[YELLOW_LIGHT] == 0 &&
            light_state[GREEN_LIGHT] == 0) {
            pedestrian_crossing();
        }

        sleep(1);
    }
}