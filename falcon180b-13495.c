//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

int main() {
    int state = RED;
    int duration[3] = {5, 2, 5}; //seconds
    int i = 0;
    int j = 0;
    int k = 0;

    while(1) {
        system("clear");
        printf("Traffic Light Controller\n");
        printf("Current state: ");
        switch(state) {
            case RED:
                printf("RED\n");
                break;
            case YELLOW:
                printf("YELLOW\n");
                break;
            case GREEN:
                printf("GREEN\n");
                break;
            default:
                printf("INVALID\n");
                break;
        }
        printf("Duration left for current state: %d seconds\n", duration[state]);

        if(duration[state] == 0) {
            state = (state + 1) % 3;
            duration[state] = rand() % 6 + 1;
            printf("State changed to %s\n", (state == RED)? "RED" : (state == YELLOW)? "YELLOW" : "GREEN");
        } else {
            duration[state]--;
        }

        for(i=0; i<3; i++) {
            if(i == state) {
                printf("\033[1;32m%s\033[0m", (i == RED)? "|" : (i == YELLOW)? "." : "-");
            } else {
                printf("\033[1;31m%s\033[0m", (i == RED)? "|" : (i == YELLOW)? "." : "-");
            }
        }
        printf("\n");

        usleep(1000000);
    }

    return 0;
}