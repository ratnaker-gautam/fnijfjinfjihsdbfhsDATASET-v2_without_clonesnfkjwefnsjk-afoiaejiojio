//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN 3

int main() {
    int state = RED;
    int next_state = 0;
    int count = 0;
    int pedestrian_count = 0;
    int pedestrian_limit = 10;
    int pedestrian_request = 0;

    printf("Traffic Light Controller starting...\n");

    while(1) {
        if(state == RED) {
            printf("Traffic Light is RED\n");
            next_state = GREEN;
        }
        else if(state == YELLOW) {
            printf("Traffic Light is YELLOW\n");
            next_state = RED;
        }
        else if(state == GREEN) {
            printf("Traffic Light is GREEN\n");
            next_state = YELLOW;
        }
        else if(state == PEDESTRIAN) {
            printf("Pedestrian crossing...\n");
            next_state = RED;
        }

        if(next_state!= state) {
            state = next_state;
            count = 0;
        }
        else {
            count++;
        }

        if(state == GREEN && count == 30) {
            next_state = YELLOW;
        }
        else if(state == YELLOW && count == 5) {
            next_state = RED;
        }
        else if(state == PEDESTRIAN && count == 20) {
            next_state = GREEN;
        }

        if(state == PEDESTRIAN) {
            pedestrian_count++;
            if(pedestrian_count == pedestrian_limit) {
                pedestrian_request = 1;
            }
        }
        else {
            pedestrian_count = 0;
        }

        if(pedestrian_request == 1) {
            next_state = PEDESTRIAN;
            pedestrian_request = 0;
        }

        sleep(1);
    }

    return 0;
}