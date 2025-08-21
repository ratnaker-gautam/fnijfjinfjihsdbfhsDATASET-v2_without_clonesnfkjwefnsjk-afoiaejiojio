//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define GREEN_LIGHT 2
#define YELLOW_LIGHT 3
#define PEDESTRIAN_LIGHT 4

int main() {
    int light_state = RED_LIGHT;
    int pedestrian_light_state = PEDESTRIAN_LIGHT;
    int counter = 0;
    int random_num;

    srand(time(NULL));

    while (1) {
        if (light_state == RED_LIGHT) {
            printf("Traffic light is red.\n");
            if (counter == 0) {
                random_num = rand() % 3;
                if (random_num == 0) {
                    pedestrian_light_state = PEDESTRIAN_LIGHT;
                } else if (random_num == 1) {
                    pedestrian_light_state = YELLOW_LIGHT;
                } else {
                    pedestrian_light_state = GREEN_LIGHT;
                }
            }
            counter++;
        } else if (light_state == GREEN_LIGHT) {
            printf("Traffic light is green.\n");
            if (counter == 5) {
                light_state = YELLOW_LIGHT;
                counter = 0;
            }
        } else if (light_state == YELLOW_LIGHT) {
            printf("Traffic light is yellow.\n");
            if (counter == 3) {
                light_state = RED_LIGHT;
                counter = 0;
            }
        }

        if (pedestrian_light_state == PEDESTRIAN_LIGHT) {
            printf("Pedestrian light is off.\n");
        } else if (pedestrian_light_state == GREEN_LIGHT) {
            printf("Pedestrian light is green.\n");
        } else if (pedestrian_light_state == YELLOW_LIGHT) {
            printf("Pedestrian light is yellow.\n");
        }

        sleep(1);
    }

    return 0;
}