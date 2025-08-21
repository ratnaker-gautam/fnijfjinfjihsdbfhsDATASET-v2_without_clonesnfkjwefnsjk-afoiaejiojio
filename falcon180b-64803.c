//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define RED_PEDESTRIAN_LIGHT 5
#define YELLOW_PEDESTRIAN_LIGHT 6
#define GREEN_PEDESTRIAN_LIGHT 7

int main() {
    int light = RED_LIGHT;
    int pedestrian_light = RED_PEDESTRIAN_LIGHT;
    int count = 0;
    time_t start_time, end_time;

    srand(time(NULL));

    printf("Traffic Light Controller\n");
    printf("------------------------\n");

    start_time = time(NULL);
    while (1) {
        if (count == 0) {
            light = (rand() % 3) + 1;
        }
        if (light == RED_LIGHT) {
            printf("Red light for vehicles\n");
            printf("Green light for pedestrians\n");
            pedestrian_light = GREEN_PEDESTRIAN_LIGHT;
        }
        else if (light == YELLOW_LIGHT) {
            printf("Yellow light for vehicles\n");
            printf("Flashing red light for pedestrians\n");
            pedestrian_light = RED_PEDESTRIAN_LIGHT;
        }
        else if (light == GREEN_LIGHT) {
            printf("Green light for vehicles\n");
            printf("Red light for pedestrians\n");
            pedestrian_light = RED_PEDESTRIAN_LIGHT;
        }
        else if (light!= RED_LIGHT && light!= YELLOW_LIGHT && light!= GREEN_LIGHT) {
            printf("Invalid light\n");
        }
        if (count == 5) {
            light = (rand() % 3) + 1;
            count = 0;
        }
        count++;
        end_time = time(NULL);
        if (difftime(end_time, start_time) >= 60) {
            start_time = end_time;
            printf("\n");
        }
        usleep(1000000); // 1 second delay
    }

    return 0;
}