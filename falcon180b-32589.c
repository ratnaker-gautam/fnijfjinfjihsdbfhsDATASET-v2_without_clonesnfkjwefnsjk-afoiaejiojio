//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LIGHTS 4
#define RED 0
#define GREEN 1
#define YELLOW 2
#define LIGHT_DELAY 3

int light_states[NUM_LIGHTS] = {RED, RED, RED, RED};
int current_light = 0;

void change_light() {
    switch(light_states[current_light]) {
        case RED:
            light_states[current_light] = GREEN;
            break;
        case GREEN:
            light_states[current_light] = YELLOW;
            break;
        case YELLOW:
            light_states[current_light] = RED;
            break;
    }
}

void update_lights() {
    for(int i = 0; i < NUM_LIGHTS; i++) {
        if(light_states[i] == RED) {
            printf("Light %d is red\n", i+1);
        } else if(light_states[i] == GREEN) {
            printf("Light %d is green\n", i+1);
        } else {
            printf("Light %d is yellow\n", i+1);
        }
    }
}

int main() {
    srand(time(NULL));

    for(int i = 0; i < NUM_LIGHTS; i++) {
        light_states[i] = rand() % 3;
    }

    while(1) {
        update_lights();
        change_light();
        sleep(LIGHT_DELAY);
    }

    return 0;
}