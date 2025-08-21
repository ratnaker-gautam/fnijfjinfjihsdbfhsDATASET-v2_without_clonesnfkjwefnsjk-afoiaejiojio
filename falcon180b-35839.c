//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

#define RED_TIME 30
#define YELLOW_TIME 5
#define GREEN_TIME 25

int main() {
    int state = GREEN;
    int counter = GREEN_TIME;

    while(1) {
        switch(state) {
            case GREEN:
                printf("Green light on\n");
                break;
            case YELLOW:
                printf("Yellow light on\n");
                break;
            case RED:
                printf("Red light on\n");
                break;
        }
        if(state == GREEN) {
            counter--;
            if(counter == 0) {
                state = YELLOW;
                counter = YELLOW_TIME;
            }
        }
        else if(state == YELLOW) {
            counter--;
            if(counter == 0) {
                state = RED;
                counter = RED_TIME;
            }
        }
        else if(state == RED) {
            counter--;
            if(counter == 0) {
                state = GREEN;
                counter = GREEN_TIME;
            }
        }
        sleep(1);
    }
    return 0;
}