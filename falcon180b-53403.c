//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define NUM_LIGHTS 4

int main() {
    int light_state[NUM_LIGHTS] = {RED_LIGHT, YELLOW_LIGHT, GREEN_LIGHT, PEDESTRIAN_LIGHT};
    int current_light = 0;
    int light_duration[NUM_LIGHTS] = {10, 5, 15, 30};

    srand(time(NULL));

    while (1) {
        printf("Current light: %d\n", light_state[current_light]);
        fflush(stdout);

        switch (light_state[current_light]) {
            case RED_LIGHT:
                printf("All traffic must come to a complete stop.\n");
                break;
            case YELLOW_LIGHT:
                printf("Traffic may proceed with caution.\n");
                break;
            case GREEN_LIGHT:
                printf("Traffic may proceed freely.\n");
                break;
            case PEDESTRIAN_LIGHT:
                printf("Pedestrians may cross the street.\n");
                break;
        }

        int duration = light_duration[current_light] + rand() % 5;
        int i;
        for (i = 0; i < duration; i++) {
            printf("\r%d seconds remaining...", duration - i);
            fflush(stdout);
            sleep(1);
        }

        current_light = (current_light + 1) % NUM_LIGHTS;
        light_state[current_light] = rand() % NUM_LIGHTS;
    }

    return 0;
}