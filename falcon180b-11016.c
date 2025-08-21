//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define RED 0
#define GREEN 1
#define YELLOW 2
#define PEDESTRIAN 3
#define RED_PEDESTRIAN 4

void traffic_light(int light) {
    switch(light) {
        case RED:
            printf("Stop! Red light!\n");
            break;
        case GREEN:
            printf("Go! Green light!\n");
            break;
        case YELLOW:
            printf("Slow down! Yellow light!\n");
            break;
        case PEDESTRIAN:
            printf("Pedestrians crossing! Stop!\n");
            break;
        case RED_PEDESTRIAN:
            printf("Stop! Red light for pedestrians!\n");
            break;
        default:
            printf("Invalid traffic light!\n");
            break;
    }
}

int main(void) {
    srand(time(NULL));
    bool pedestrian_light = false;
    int traffic_light_state = RED;

    while(true) {
        if(traffic_light_state == RED || traffic_light_state == RED_PEDESTRIAN) {
            traffic_light_state = GREEN;
        } else if(traffic_light_state == GREEN) {
            traffic_light_state = YELLOW;
        } else if(traffic_light_state == YELLOW) {
            traffic_light_state = RED;
        } else if(traffic_light_state == PEDESTRIAN) {
            traffic_light_state = RED_PEDESTRIAN;
        } else {
            traffic_light_state = RED;
        }

        if(pedestrian_light) {
            traffic_light(PEDESTRIAN);
        } else {
            traffic_light(traffic_light_state);
        }

        int random_number = rand() % 10;
        if(random_number == 0) {
            pedestrian_light = true;
        } else {
            pedestrian_light = false;
        }

        usleep(1000000); // 1 second delay
    }

    return 0;
}