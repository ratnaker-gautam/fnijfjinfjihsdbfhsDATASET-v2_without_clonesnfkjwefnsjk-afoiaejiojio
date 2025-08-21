//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3
#define NUM_LIGHTS 4

int main() {
    int light_state[NUM_LIGHTS] = {RED_LIGHT, RED_LIGHT, RED_LIGHT, RED_LIGHT};
    int current_light = 0;
    int light_duration[NUM_LIGHTS] = {10, 5, 15, 5}; // seconds

    srand(time(NULL));

    while(1) {
        printf("Sherlock Holmes' Traffic Light Controller\n");

        for(int i=0; i<NUM_LIGHTS; i++) {
            if(light_state[i] == RED_LIGHT) {
                printf("Light %d is red\n", i+1);
            }
            else if(light_state[i] == YELLOW_LIGHT) {
                printf("Light %d is yellow\n", i+1);
            }
            else if(light_state[i] == GREEN_LIGHT) {
                printf("Light %d is green\n", i+1);
            }
            else if(light_state[i] == PEDESTRIAN_LIGHT) {
                printf("Light %d is for pedestrians\n", i+1);
            }
        }

        printf("\n");
        system("clear");

        switch(light_state[current_light]) {
            case RED_LIGHT:
                printf("Current light is red\n");
                break;
            case YELLOW_LIGHT:
                printf("Current light is yellow\n");
                break;
            case GREEN_LIGHT:
                printf("Current light is green\n");
                break;
            case PEDESTRIAN_LIGHT:
                printf("Current light is for pedestrians\n");
                break;
            default:
                printf("Invalid light state\n");
        }

        printf("\n");
        system("clear");

        int next_light = (current_light + 1) % NUM_LIGHTS;
        int duration = light_duration[next_light] * 1000; // milliseconds

        printf("Switching to %s light in %d ms\n",
               (next_light == 0)? "red" : (next_light == 1)? "yellow" :
               (next_light == 2)? "green" : "pedestrian",
               duration);

        usleep(duration);

        light_state[current_light] = light_state[next_light];
        current_light = next_light;
    }

    return 0;
}