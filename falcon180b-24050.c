//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define CROSSWALK_LIGHT 4
#define PEDESTRIAN_LIGHT 5

#define LIGHT_PERIOD 10

#define NUM_ROADS 4
#define NUM_CROSSWALKS 2

int main() {
    int road_lights[NUM_ROADS] = {RED_LIGHT, RED_LIGHT, RED_LIGHT, RED_LIGHT};
    int crosswalk_lights[NUM_CROSSWALKS] = {RED_LIGHT, RED_LIGHT};

    int road_light_index = 0;
    int crosswalk_light_index = 0;

    while (1) {
        for (int i = 0; i < NUM_ROADS; i++) {
            printf("Road %d: ", i + 1);
            switch (road_lights[road_light_index % NUM_ROADS]) {
                case RED_LIGHT:
                    printf("RED\n");
                    break;
                case YELLOW_LIGHT:
                    printf("YELLOW\n");
                    break;
                case GREEN_LIGHT:
                    printf("GREEN\n");
                    break;
            }
            road_light_index++;
            sleep(LIGHT_PERIOD);
        }

        for (int i = 0; i < NUM_CROSSWALKS; i++) {
            printf("Crosswalk %d: ", i + 1);
            switch (crosswalk_lights[crosswalk_light_index % NUM_CROSSWALKS]) {
                case RED_LIGHT:
                    printf("RED\n");
                    break;
                case GREEN_LIGHT:
                    printf("GREEN\n");
                    break;
            }
            crosswalk_light_index++;
            sleep(LIGHT_PERIOD);
        }
    }

    return 0;
}