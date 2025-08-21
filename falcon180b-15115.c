//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

void traffic_light(int light) {
    switch (light) {
        case RED:
            printf("Red light\n");
            break;
        case YELLOW:
            printf("Yellow light\n");
            break;
        case GREEN:
            printf("Green light\n");
            break;
        default:
            printf("Invalid light\n");
            break;
    }
}

int main() {
    int light = RED;
    int duration = 10; //seconds

    while (1) {
        traffic_light(light);

        switch (light) {
            case RED:
                light = GREEN;
                break;
            case YELLOW:
                light = RED;
                break;
            case GREEN:
                light = YELLOW;
                break;
            default:
                break;
        }

        int wait_time = rand() % duration + 1; //wait between 1 and 10 seconds
        printf("Waiting for %d seconds...\n", wait_time);
        sleep(wait_time);
    }

    return 0;
}