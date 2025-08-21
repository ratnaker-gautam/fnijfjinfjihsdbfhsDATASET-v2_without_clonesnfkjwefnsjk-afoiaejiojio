//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define NUM_LIGHTS 4
#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define RED_LIGHT 3

#define GREEN_TIME 10
#define YELLOW_TIME 5
#define RED_TIME 15

int main() {
    int light_state[NUM_LIGHTS] = {GREEN_LIGHT, GREEN_LIGHT, GREEN_LIGHT, GREEN_LIGHT};
    int current_light = 0;

    while(1) {
        for(int i = 0; i < NUM_LIGHTS; i++) {
            printf("Light %d: ", i+1);
            if(light_state[i] == GREEN_LIGHT) {
                printf("Green\n");
            } else if(light_state[i] == YELLOW_LIGHT) {
                printf("Yellow\n");
            } else if(light_state[i] == RED_LIGHT) {
                printf("Red\n");
            }
        }

        if(current_light == NUM_LIGHTS - 1) {
            current_light = 0;
        } else {
            current_light++;
        }

        switch(light_state[current_light]) {
            case GREEN_LIGHT:
                printf("Switching to yellow light...\n");
                light_state[current_light] = YELLOW_LIGHT;
                break;
            case YELLOW_LIGHT:
                printf("Switching to red light...\n");
                light_state[current_light] = RED_LIGHT;
                break;
            case RED_LIGHT:
                printf("Switching to green light...\n");
                light_state[current_light] = GREEN_LIGHT;
                break;
        }

        sleep(GREEN_TIME);
    }

    return 0;
}