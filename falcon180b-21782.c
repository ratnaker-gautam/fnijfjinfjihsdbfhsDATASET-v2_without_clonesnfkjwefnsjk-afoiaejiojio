//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int green_duration = 30;
    int yellow_duration = 5;
    int red_duration = 30;
    int current_light = 0;
    int timer = 0;
    int green_timer = 0;
    int yellow_timer = 0;
    int red_timer = 0;

    printf("Traffic Light Controller\n");
    printf("Green light duration: %d seconds\n", green_duration);
    printf("Yellow light duration: %d seconds\n", yellow_duration);
    printf("Red light duration: %d seconds\n", red_duration);

    while (1) {
        switch (current_light) {
            case 0:
                printf("Green light on\n");
                green_timer = green_duration;
                break;
            case 1:
                printf("Yellow light on\n");
                yellow_timer = yellow_duration;
                break;
            case 2:
                printf("Red light on\n");
                red_timer = red_duration;
                break;
        }

        while (timer < green_timer) {
            printf("Green light on\n");
            timer++;
            sleep(1);
        }

        while (timer < yellow_timer) {
            printf("Yellow light on\n");
            timer++;
            sleep(1);
        }

        while (timer < red_timer) {
            printf("Red light on\n");
            timer++;
            sleep(1);
        }

        current_light++;

        if (current_light > 2) {
            current_light = 0;
        }

        timer = 0;
    }

    return 0;
}