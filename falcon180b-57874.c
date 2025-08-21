//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN_RED 4
#define PEDESTRIAN_GREEN 5

#define INTERSECTION_SIZE 4
#define PEDESTRIAN_LIGHT_DURATION 10
#define GREEN_LIGHT_DURATION 30
#define YELLOW_LIGHT_DURATION 3
#define RED_LIGHT_DURATION 30
#define PEDESTRIAN_RED_LIGHT_DURATION 30
#define PEDESTRIAN_GREEN_LIGHT_DURATION 30

int current_light = RED;
int pedestrian_light = PEDESTRIAN_RED;
int intersection_size = INTERSECTION_SIZE;
int green_light_duration = GREEN_LIGHT_DURATION;
int yellow_light_duration = YELLOW_LIGHT_DURATION;
int red_light_duration = RED_LIGHT_DURATION;
int pedestrian_red_light_duration = PEDESTRIAN_RED_LIGHT_DURATION;
int pedestrian_green_light_duration = PEDESTRIAN_GREEN_LIGHT_DURATION;

void change_light() {
    if (current_light == RED) {
        current_light = GREEN;
        pedestrian_light = PEDESTRIAN_RED;
    } else if (current_light == GREEN) {
        current_light = YELLOW;
        pedestrian_light = PEDESTRIAN_RED;
    } else if (current_light == YELLOW) {
        current_light = RED;
        pedestrian_light = PEDESTRIAN_GREEN;
    } else {
        current_light = GREEN;
        pedestrian_light = PEDESTRIAN_RED;
    }
}

void pedestrian_change_light() {
    if (pedestrian_light == PEDESTRIAN_RED) {
        pedestrian_light = PEDESTRIAN_GREEN;
    } else {
        pedestrian_light = PEDESTRIAN_RED;
    }
}

int main() {
    srand(time(NULL));
    int intersection[INTERSECTION_SIZE];
    for (int i = 0; i < INTERSECTION_SIZE; i++) {
        intersection[i] = rand() % 2;
    }

    while (1) {
        for (int i = 0; i < intersection_size; i++) {
            if (intersection[i] == 1) {
                printf("Car %d is waiting at the intersection.\n", i+1);
            }
        }

        if (current_light == RED) {
            printf("The traffic light is red. All cars must stop.\n");
        } else if (current_light == GREEN) {
            printf("The traffic light is green. Cars can go.\n");
        } else if (current_light == YELLOW) {
            printf("The traffic light is yellow. Cars should slow down.\n");
        }

        if (pedestrian_light == PEDESTRIAN_GREEN) {
            printf("The pedestrian light is green. Pedestrians can cross.\n");
        } else if (pedestrian_light == PEDESTRIAN_RED) {
            printf("The pedestrian light is red. Pedestrians must wait.\n");
        }

        change_light();
        pedestrian_change_light();

        for (int i = 0; i < intersection_size; i++) {
            if (intersection[i] == 1) {
                printf("Car %d is waiting at the intersection.\n", i+1);
            }
        }

        sleep(green_light_duration);
    }

    return 0;
}