//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define CROSS_ROAD_TIME 5
#define PEDESTRIAN_TIME 10
#define TOTAL_CYCLE_TIME (CROSS_ROAD_TIME + PEDESTRIAN_TIME)

void traffic_light_controller(int* current_light, int* timer) {
    switch(*current_light) {
        case RED_LIGHT:
            *timer = TOTAL_CYCLE_TIME;
            printf("Thee knights approach the crossroads from the north and east. ");
            printf("Thee squires hold their horses steady, awaiting the signal to proceed.\n");
            break;
        case YELLOW_LIGHT:
            if (*timer > CROSS_ROAD_TIME) {
                *current_light = GREEN_LIGHT;
                *timer = 0;
                printf("Thee knights spur their steeds forward, crossing the junction with haste.\n");
            } else {
                *timer++;
                printf("Thee squires ready their lances, preparing for the charge.\n");
            }
            break;
        case GREEN_LIGHT:
            if (*timer > PEDESTRIAN_TIME) {
                *current_light = YELLOW_LIGHT;
                *timer = 0;
                printf("Thee knights have passed, and now the peasants may cross the road.\n");
            } else {
                *timer++;
                printf("Thee peasants wait patiently by the roadside, watching for their chance to cross.\n");
            }
            break;
        default:
            printf("Error: Invalid traffic light state.\n");
            exit(1);
    }
}

int main() {
    int current_light = RED_LIGHT;
    int timer = 0;

    srand(time(NULL));

    while (1) {
        traffic_light_controller(&current_light, &timer);

        if (current_light == RED_LIGHT) {
            printf("Thee traffic light shines a deep crimson, forbidding all to pass.\n");
        } else if (current_light == YELLOW_LIGHT) {
            printf("Thee traffic light glows a golden hue, warning of danger ahead.\n");
        } else if (current_light == GREEN_LIGHT) {
            printf("Thee traffic light shines a verdant green, granting safe passage to all.\n");
        }

        sleep(1);
    }

    return 0;
}