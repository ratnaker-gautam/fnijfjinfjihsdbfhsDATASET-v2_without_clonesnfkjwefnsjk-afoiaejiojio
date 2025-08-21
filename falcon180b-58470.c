//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define LIGHT_CHANGE_TIME 5

int main() {
    int current_light = RED_LIGHT;
    int light_status[3] = {RED_LIGHT, YELLOW_LIGHT, GREEN_LIGHT};
    int light_change_time[3] = {LIGHT_CHANGE_TIME, LIGHT_CHANGE_TIME, LIGHT_CHANGE_TIME};
    int light_change_counter[3] = {0, 0, 0};

    srand(time(NULL));

    while(1) {
        printf("Current light: %d\n", current_light);

        switch(current_light) {
            case RED_LIGHT:
                printf("Red light is on.\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on.\n");
                break;
            case GREEN_LIGHT:
                printf("Green light is on.\n");
                break;
            default:
                printf("Invalid light.\n");
                break;
        }

        for(int i=0; i<3; i++) {
            light_change_counter[i]++;

            if(light_change_counter[i] >= light_change_time[i]) {
                current_light = light_status[i];
                light_change_counter[i] = 0;
            }
        }

        printf("\n");
        sleep(1);
    }

    return 0;
}