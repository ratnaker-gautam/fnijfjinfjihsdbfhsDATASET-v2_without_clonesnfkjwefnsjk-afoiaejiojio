//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main() {
    int green_time = 30;
    int yellow_time = 5;
    int red_time = 20;
    int time_left = green_time;
    int current_color = 1;

    printf("Starting traffic light...\n");

    while (1) {
        switch (current_color) {
            case 1:
                printf("Green light is on.\n");
                time_left = green_time;
                break;
            case 2:
                printf("Yellow light is on.\n");
                time_left = yellow_time;
                break;
            case 3:
                printf("Red light is on.\n");
                time_left = red_time;
                break;
            default:
                printf("Invalid color!\n");
                exit(1);
        }

        for (int i = time_left; i > 0; i--) {
            printf("%d seconds left...\n", i);
            sleep(1);
        }

        switch (current_color) {
            case 1:
                current_color = 2;
                break;
            case 2:
                current_color = 3;
                break;
            case 3:
                current_color = 1;
                break;
            default:
                printf("Invalid color!\n");
                exit(1);
        }

        time_left = current_color * 5;
    }

    return 0;
}