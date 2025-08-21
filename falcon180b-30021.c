//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN_GREEN 4
#define PEDESTRIAN_RED 5

enum traffic_light_state {
    RED_TO_GREEN,
    GREEN_TO_YELLOW,
    YELLOW_TO_RED,
    GREEN_TO_PEDESTRIAN,
    PEDESTRIAN_TO_RED
};

void traffic_light_controller(int duration) {
    int current_state = RED_TO_GREEN;
    time_t start_time = time(NULL);

    while (difftime(time(NULL), start_time) < duration) {
        switch (current_state) {
            case RED_TO_GREEN:
                printf("Traffic light is red\n");
                current_state = GREEN_TO_YELLOW;
                break;
            case GREEN_TO_YELLOW:
                printf("Traffic light is green\n");
                current_state = YELLOW_TO_RED;
                break;
            case YELLOW_TO_RED:
                printf("Traffic light is yellow\n");
                current_state = RED_TO_GREEN;
                break;
            case GREEN_TO_PEDESTRIAN:
                printf("Traffic light is green for pedestrians\n");
                current_state = PEDESTRIAN_TO_RED;
                break;
            case PEDESTRIAN_TO_RED:
                printf("Traffic light is red for pedestrians\n");
                current_state = RED_TO_GREEN;
                break;
        }
        sleep(1);
    }
}

int main() {
    int duration = 60; // in seconds
    traffic_light_controller(duration);
    return 0;
}