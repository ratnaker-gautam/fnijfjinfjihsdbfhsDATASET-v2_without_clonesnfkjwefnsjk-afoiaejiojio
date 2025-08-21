//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

void traffic_light(int state) {
    switch(state) {
        case RED:
            printf("The traffic light is red.\n");
            break;
        case YELLOW:
            printf("The traffic light is yellow.\n");
            break;
        case GREEN:
            printf("The traffic light is green.\n");
            break;
        default:
            printf("Invalid traffic light state.\n");
            break;
    }
}

int main() {
    int state = RED;
    int red_time = 10; // seconds
    int yellow_time = 3; // seconds
    int green_time = 20; // seconds
    int cycle_time = red_time + yellow_time + green_time;

    srand(time(NULL));

    while(1) {
        traffic_light(state);

        switch(state) {
            case RED:
                printf("The traffic light is red.\n");
                break;
            case YELLOW:
                printf("The traffic light is yellow.\n");
                break;
            case GREEN:
                printf("The traffic light is green.\n");
                break;
            default:
                printf("Invalid traffic light state.\n");
                break;
        }

        int random_time = rand() % cycle_time;

        if(random_time < red_time) {
            state = RED;
        } else if(random_time < red_time + yellow_time) {
            state = YELLOW;
        } else {
            state = GREEN;
        }

        sleep(random_time);
    }

    return 0;
}