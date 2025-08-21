//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define NUM_LIGHTS 4

#define RED_LIGHT_DURATION 30
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 25
#define PEDESTRIAN_LIGHT_DURATION 15

typedef struct {
    int light_type;
    int duration;
} light_t;

void traffic_light_controller(light_t lights[], int num_lights) {
    int i;

    for (i = 0; i < num_lights; i++) {
        switch (lights[i].light_type) {
            case RED_LIGHT:
                printf("Red light is on\n");
                fflush(stdout);
                sleep(lights[i].duration);
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on\n");
                fflush(stdout);
                sleep(lights[i].duration);
                break;
            case GREEN_LIGHT:
                printf("Green light is on\n");
                fflush(stdout);
                sleep(lights[i].duration);
                break;
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian light is on\n");
                fflush(stdout);
                sleep(lights[i].duration);
                break;
            default:
                printf("Invalid light type\n");
                fflush(stdout);
        }
    }
}

int main() {
    light_t lights[NUM_LIGHTS];

    lights[0].light_type = RED_LIGHT;
    lights[0].duration = RED_LIGHT_DURATION;

    lights[1].light_type = GREEN_LIGHT;
    lights[1].duration = GREEN_LIGHT_DURATION;

    lights[2].light_type = YELLOW_LIGHT;
    lights[2].duration = YELLOW_LIGHT_DURATION;

    lights[3].light_type = PEDESTRIAN_LIGHT;
    lights[3].duration = PEDESTRIAN_LIGHT_DURATION;

    traffic_light_controller(lights, NUM_LIGHTS);

    return 0;
}