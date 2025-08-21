//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define NUM_LIGHTS 5

#define LIGHT_DURATION 10 // seconds
#define PEDESTRIAN_DURATION 20 // seconds

int main() {
    int current_light = RED_LIGHT;
    int countdown[NUM_LIGHTS] = {LIGHT_DURATION, LIGHT_DURATION, LIGHT_DURATION, PEDESTRIAN_DURATION, PEDESTRIAN_DURATION};
    char light_colors[NUM_LIGHTS][20] = {"Red", "Yellow", "Green", "Pedestrian", "Pedestrian"};
    char *light_color;

    srand(time(NULL));

    while(1) {
        printf("Current light: %s\n", light_colors[current_light]);
        printf("Time left: %d seconds\n\n", countdown[current_light]);

        if(current_light == RED_LIGHT) {
            light_color = "Red";
        } else if(current_light == YELLOW_LIGHT) {
            light_color = "Yellow";
        } else if(current_light == GREEN_LIGHT) {
            light_color = "Green";
        } else if(current_light == PEDESTRIAN_LIGHT) {
            light_color = "Pedestrian";
        }

        if(countdown[current_light] == 0) {
            if(current_light == PEDESTRIAN_LIGHT) {
                current_light = (rand() % NUM_LIGHTS);
            } else {
                current_light++;
                if(current_light == NUM_LIGHTS) {
                    current_light = RED_LIGHT;
                }
            }
            countdown[current_light] = LIGHT_DURATION;
        } else {
            countdown[current_light]--;
        }

        sleep(1);
    }

    return 0;
}