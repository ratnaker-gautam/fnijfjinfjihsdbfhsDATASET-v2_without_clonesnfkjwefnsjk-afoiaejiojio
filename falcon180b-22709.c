//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

#define RED_TIME 10
#define YELLOW_TIME 5
#define GREEN_TIME 20

int main() {
    int light = RED;
    int time = GREEN_TIME;
    int timer = 0;

    printf("Traffic Light Controller\n");

    while(1) {
        switch(light) {
            case RED:
                printf("Light is RED\n");
                timer = 0;
                break;
            case YELLOW:
                printf("Light is YELLOW\n");
                timer = 0;
                break;
            case GREEN:
                printf("Light is GREEN\n");
                timer = 0;
                break;
        }

        time--;
        if(time == 0) {
            switch(light) {
                case RED:
                    light = GREEN;
                    time = GREEN_TIME;
                    break;
                case YELLOW:
                    light = RED;
                    time = RED_TIME;
                    break;
                case GREEN:
                    light = YELLOW;
                    time = YELLOW_TIME;
                    break;
            }
        }

        timer++;
        if(timer == 5) {
            printf("Pedestrian crossing\n");
            timer = 0;
        }
        if(timer == 10) {
            printf("Emergency vehicle passing\n");
            timer = 0;
        }

        sleep(1);
    }

    return 0;
}