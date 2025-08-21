//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define RED_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define EMERGENCY_VEHICLE_LIGHT 5

#define GREEN_TIME 30
#define YELLOW_TIME 3
#define RED_TIME 30
#define PEDESTRIAN_TIME 30
#define EMERGENCY_VEHICLE_TIME 10

int main() {

    int current_light = GREEN_LIGHT;
    int time_left = GREEN_TIME;
    int pedestrian_time_left = PEDESTRIAN_TIME;
    int emergency_vehicle_time_left = EMERGENCY_VEHICLE_TIME;

    while (1) {

        if (current_light == GREEN_LIGHT) {

            printf("Green light for vehicles\n");

            if (time_left == 0) {
                current_light = YELLOW_LIGHT;
                time_left = YELLOW_TIME;
            } else {
                time_left--;
            }

        } else if (current_light == YELLOW_LIGHT) {

            printf("Yellow light for vehicles\n");

            if (time_left == 0) {
                current_light = RED_LIGHT;
                time_left = RED_TIME;
            } else {
                time_left--;
            }

        } else if (current_light == RED_LIGHT) {

            printf("Red light for vehicles\n");

            if (time_left == 0) {
                current_light = GREEN_LIGHT;
                time_left = GREEN_TIME;
            } else {
                time_left--;
            }

        } else if (current_light == PEDESTRIAN_LIGHT) {

            printf("Green light for pedestrians\n");

            if (pedestrian_time_left == 0) {
                current_light = RED_LIGHT;
                pedestrian_time_left = PEDESTRIAN_TIME;
            } else {
                pedestrian_time_left--;
            }

        } else if (current_light == EMERGENCY_VEHICLE_LIGHT) {

            printf("Green light for emergency vehicles\n");

            if (emergency_vehicle_time_left == 0) {
                current_light = RED_LIGHT;
                emergency_vehicle_time_left = EMERGENCY_VEHICLE_TIME;
            } else {
                emergency_vehicle_time_left--;
            }

        }

        sleep(1);
    }

    return 0;
}