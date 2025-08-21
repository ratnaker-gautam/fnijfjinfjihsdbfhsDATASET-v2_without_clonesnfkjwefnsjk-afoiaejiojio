//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define NUM_LIGHTS 4
#define LIGHT_DURATION 10 // in seconds
#define PEDESTRIAN_DURATION 20 // in seconds

void light_change(int* lights, int num_lights) {
    int i;
    for(i=0; i<num_lights; i++) {
        lights[i]++;
        if(lights[i] > GREEN_LIGHT) {
            lights[i] = RED_LIGHT;
        }
    }
}

void pedestrian_light_change(int* lights, int num_lights) {
    int i;
    for(i=0; i<num_lights; i++) {
        if(lights[i] == GREEN_LIGHT) {
            lights[i] = RED_LIGHT;
        } else if(lights[i] == RED_LIGHT) {
            lights[i] = PEDESTRIAN_LIGHT;
        } else if(lights[i] == PEDESTRIAN_LIGHT) {
            lights[i] = GREEN_LIGHT;
        }
    }
}

void display_lights(int* lights, int num_lights) {
    int i;
    for(i=0; i<num_lights; i++) {
        switch(lights[i]) {
            case RED_LIGHT:
                printf("R");
                break;
            case YELLOW_LIGHT:
                printf("Y");
                break;
            case GREEN_LIGHT:
                printf("G");
                break;
            case PEDESTRIAN_LIGHT:
                printf("P");
                break;
            default:
                printf("X");
                break;
        }
    }
    printf("\n");
}

int main() {
    int lights[NUM_LIGHTS];
    int i;
    for(i=0; i<NUM_LIGHTS; i++) {
        lights[i] = RED_LIGHT;
    }
    while(1) {
        light_change(lights, NUM_LIGHTS);
        display_lights(lights, NUM_LIGHTS);
        sleep(LIGHT_DURATION);
    }
    return 0;
}