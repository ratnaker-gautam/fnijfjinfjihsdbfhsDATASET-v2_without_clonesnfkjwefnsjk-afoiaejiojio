//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_GREEN 4

#define RED_LIGHT_DURATION 10 // in seconds
#define YELLOW_LIGHT_DURATION 3 // in seconds
#define GREEN_LIGHT_DURATION 20 // in seconds
#define PEDESTRIAN_GREEN_DURATION 15 // in seconds

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_light = RED_LIGHT;
    int duration = RED_LIGHT_DURATION;
    time_t start_time;

    srand(time(NULL));
    start_time = time(NULL);

    while (1) {
        printf("Current light: ");
        switch (current_light) {
            case RED_LIGHT:
                printf("Red\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow\n");
                break;
            case GREEN_LIGHT:
                printf("Green\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("Pedestrian green\n");
                break;
        }

        printf("Pedestrian light: ");
        switch (pedestrian_light) {
            case RED_LIGHT:
                printf("Red\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow\n");
                break;
            case GREEN_LIGHT:
                printf("Green\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("Pedestrian green\n");
                break;
        }

        if (current_light == RED_LIGHT && pedestrian_light == RED_LIGHT) {
            printf("All lights are red.\n");
        } else if (current_light == GREEN_LIGHT && pedestrian_light == RED_LIGHT) {
            printf("Cars can go, pedestrians must stop.\n");
        } else if (current_light == RED_LIGHT && pedestrian_light == GREEN_LIGHT) {
            printf("Cars must stop, pedestrians can go.\n");
        } else if (current_light == YELLOW_LIGHT && pedestrian_light == RED_LIGHT) {
            printf("Cars must stop soon, pedestrians must stop.\n");
        } else if (current_light == YELLOW_LIGHT && pedestrian_light == GREEN_LIGHT) {
            printf("Cars must stop soon, pedestrians can go.\n");
        }

        if (duration == 0) {
            switch (current_light) {
                case RED_LIGHT:
                    current_light = GREEN_LIGHT;
                    pedestrian_light = RED_LIGHT;
                    duration = GREEN_LIGHT_DURATION;
                    break;
                case YELLOW_LIGHT:
                    current_light = RED_LIGHT;
                    pedestrian_light = GREEN_LIGHT;
                    duration = RED_LIGHT_DURATION;
                    break;
                case GREEN_LIGHT:
                    current_light = YELLOW_LIGHT;
                    pedestrian_light = RED_LIGHT;
                    duration = YELLOW_LIGHT_DURATION;
                    break;
                case PEDESTRIAN_GREEN:
                    current_light = RED_LIGHT;
                    pedestrian_light = YELLOW_LIGHT;
                    duration = PEDESTRIAN_GREEN_DURATION;
                    break;
            }
        } else {
            duration--;
        }

        time_t current_time = time(NULL);
        int seconds_elapsed = difftime(current_time, start_time);

        if (seconds_elapsed >= duration) {
            duration = 0;
        }

        usleep(1000000 - (duration * 1000000) / GREEN_LIGHT_DURATION);
    }

    return 0;
}