//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

int main() {
    int state = RED;
    int light = 0;
    int green_time = 10;
    int yellow_time = 3;
    int red_time = 20;
    int counter = 0;
    int light_duration = 0;
    int total_time = green_time + yellow_time + red_time;

    printf("Welcome to the Happy Traffic Light Controller!\n");
    printf("Press any key to start the lights.\n");
    getchar();

    while (1) {
        switch (state) {
            case RED:
                printf("The light is red. Please wait...\n");
                light_duration = red_time;
                break;
            case YELLOW:
                printf("The light is yellow. Get ready to go...\n");
                light_duration = yellow_time;
                break;
            case GREEN:
                printf("The light is green. Go, go, go!\n");
                light_duration = green_time;
                break;
        }

        light = (light + 1) % 3;

        if (light == RED) {
            state = RED;
        } else if (light == YELLOW) {
            state = YELLOW;
        } else {
            state = GREEN;
        }

        counter++;

        if (counter == total_time) {
            counter = 0;
            state = (state + 1) % 3;
        }

        printf("The light is %s for %d seconds.\n", (light == RED)? "red" : (light == YELLOW)? "yellow" : "green", light_duration);
        fflush(stdout);

        light_duration--;

        if (light_duration == 0) {
            printf("\n");
        }

        sleep(1);
    }

    return 0;
}