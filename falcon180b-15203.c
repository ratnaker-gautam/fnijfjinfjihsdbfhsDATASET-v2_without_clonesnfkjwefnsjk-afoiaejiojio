//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define LIGHT_DURATION 5
#define NUM_LIGHTS 3

int main() {
    int light_state[NUM_LIGHTS];
    int current_light = 0;
    int light_duration_ms = LIGHT_DURATION * 1000;
    
    for (int i = 0; i < NUM_LIGHTS; i++) {
        light_state[i] = RED_LIGHT;
    }
    
    while (1) {
        printf("Current light: %d\n", current_light);
        switch (light_state[current_light]) {
            case RED_LIGHT:
                printf("Red light is on\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on\n");
                break;
            case GREEN_LIGHT:
                printf("Green light is on\n");
                break;
            default:
                printf("Invalid light state\n");
                break;
        }
        
        usleep(light_duration_ms);
        
        current_light = (current_light + 1) % NUM_LIGHTS;
        
        if (light_state[current_light] == RED_LIGHT) {
            light_state[current_light] = GREEN_LIGHT;
        } else if (light_state[current_light] == YELLOW_LIGHT) {
            light_state[current_light] = RED_LIGHT;
        } else {
            light_state[current_light] = YELLOW_LIGHT;
        }
    }
    
    return 0;
}