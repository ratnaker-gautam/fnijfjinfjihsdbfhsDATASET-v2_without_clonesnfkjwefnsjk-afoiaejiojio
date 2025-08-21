//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2

int main() {
    int light_state = RED_LIGHT;
    int pedestrian_light_state = RED_LIGHT;
    int pedestrian_countdown = 0;
    int car_countdown = 0;
    int pedestrian_crossing_time = 15;
    int car_crossing_time = 30;

    printf("Traffic Light Controller\n");

    while(1) {
        system("clear");
        printf("Current light state: %s\n", light_state == RED_LIGHT? "RED" : light_state == GREEN_LIGHT? "GREEN" : "YELLOW");
        printf("Current pedestrian light state: %s\n", pedestrian_light_state == RED_LIGHT? "RED" : pedestrian_light_state == GREEN_LIGHT? "GREEN" : "YELLOW");
        printf("Pedestrian countdown: %d\n", pedestrian_countdown);
        printf("Car countdown: %d\n", car_countdown);

        if(light_state == RED_LIGHT) {
            light_state = GREEN_LIGHT;
            pedestrian_light_state = RED_LIGHT;
            pedestrian_countdown = pedestrian_crossing_time;
            car_countdown = car_crossing_time;
            printf("Lights have changed to GREEN for cars, RED for pedestrians.\n");
        }
        else if(light_state == GREEN_LIGHT) {
            light_state = YELLOW_LIGHT;
            car_countdown--;
            if(car_countdown == 0) {
                light_state = RED_LIGHT;
                pedestrian_light_state = GREEN_LIGHT;
                pedestrian_countdown = pedestrian_crossing_time;
                car_countdown = car_crossing_time;
                printf("Lights have changed to RED for cars, GREEN for pedestrians.\n");
            }
        }
        else {
            light_state = RED_LIGHT;
            pedestrian_light_state = GREEN_LIGHT;
            pedestrian_countdown--;
            if(pedestrian_countdown == 0) {
                light_state = GREEN_LIGHT;
                pedestrian_light_state = RED_LIGHT;
                pedestrian_countdown = pedestrian_crossing_time;
                car_countdown = car_crossing_time;
                printf("Lights have changed to GREEN for cars, RED for pedestrians.\n");
            }
        }

        sleep(1);
    }

    return 0;
}