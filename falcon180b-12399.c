//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define NORTH_SOUTH_LIGHTS 0
#define EAST_WEST_LIGHTS 1

#define LIGHT_CYCLE_TIME 10 // In seconds

void initialize_lights() {
    printf("Initializing the lights...\n");
    system("sleep 1");
    printf("All lights set to red.\n");
}

void change_light(int light_number, int direction, int new_light) {
    printf("Changing light %d for %s traffic to %d...\n", light_number, (direction == NORTH_SOUTH_LIGHTS)? "North-South" : "East-West", new_light);
    system("sleep 1");
}

void main() {
    int light_number = 0;
    int direction = NORTH_SOUTH_LIGHTS;
    int current_light = RED_LIGHT;

    srand(time(NULL));

    initialize_lights();

    while(1) {
        printf("Light %d for %s traffic is currently %d.\n", light_number, (direction == NORTH_SOUTH_LIGHTS)? "North-South" : "East-West", current_light);

        int random_light = rand() % 3;

        if(random_light == GREEN_LIGHT) {
            change_light(light_number, direction, GREEN_LIGHT);
        } else if(random_light == YELLOW_LIGHT) {
            change_light(light_number, direction, YELLOW_LIGHT);
        } else {
            change_light(light_number, direction, RED_LIGHT);
        }

        system("sleep " + LIGHT_CYCLE_TIME);

        light_number++;

        if(light_number >= 4) {
            light_number = 0;
            direction = (direction == NORTH_SOUTH_LIGHTS)? EAST_WEST_LIGHTS : NORTH_SOUTH_LIGHTS;
        }
    }
}