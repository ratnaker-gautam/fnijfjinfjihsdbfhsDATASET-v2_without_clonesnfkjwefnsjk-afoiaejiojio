//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: grateful
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<signal.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN 4
#define RED_TIME 10
#define YELLOW_TIME 5
#define GREEN_TIME 20
#define PED_TIME 15

int state = RED;
int count = 0;

void traffic_light(int signo) {

    switch(state) {
        case RED:
            printf("\nRed light on. Pedestrians can cross.\n");
            state = GREEN;
            break;
        case GREEN:
            printf("\nGreen light on. Vehicles can pass.\n");
            state = YELLOW;
            break;
        case YELLOW:
            printf("\nYellow light on. Get ready to stop or cross.\n");
            state = RED;
            break;
        case PEDESTRIAN:
            printf("\nPedestrian crossing. All vehicles must stop.\n");
            state = RED;
            break;
    }

    count++;

    if(count == 4) {
        count = 0;
    }

    if(state == RED) {
        printf("\nRed light on. Pedestrians can cross.\n");
        sleep(RED_TIME);
    }
    else if(state == YELLOW) {
        printf("\nYellow light on. Get ready to stop or cross.\n");
        sleep(YELLOW_TIME);
    }
    else if(state == GREEN) {
        printf("\nGreen light on. Vehicles can pass.\n");
        sleep(GREEN_TIME);
    }
    else if(state == PEDESTRIAN) {
        printf("\nPedestrian crossing. All vehicles must stop.\n");
        sleep(PED_TIME);
    }
}

int main() {

    signal(SIGINT, traffic_light);

    while(1) {
        printf("\nPress Ctrl+C to change the traffic light\n");
        sleep(1);
    }

    return 0;
}