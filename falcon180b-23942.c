//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_TIME 10
#define YELLOW_LIGHT_TIME 3
#define GREEN_LIGHT_TIME 20

void traffic_light(int light) {
    switch(light) {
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
}

int main() {
    int light = RED_LIGHT;
    int prev_light = -1;
    int count = 0;

    srand(time(NULL));

    while(count < 10) {
        light = rand() % 3;

        if(light == prev_light) {
            light = (light + 1) % 3;
        }

        prev_light = light;

        switch(light) {
            case RED_LIGHT:
                printf("Stop! Red light is on.\n");
                break;
            case YELLOW_LIGHT:
                printf("Slow down! Yellow light is on.\n");
                break;
            case GREEN_LIGHT:
                printf("Go! Green light is on.\n");
                break;
        }

        traffic_light(light);

        count++;

        sleep(1);
    }

    return 0;
}