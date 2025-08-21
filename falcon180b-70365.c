//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int red, yellow, green;
    int counter = 0;
    int cycle_time = 5; // seconds

    red = 1;
    yellow = 0;
    green = 0;

    while (1) {
        printf("Traffic Light Cycle %d\n", ++counter);

        // Red light
        if (red == 1) {
            printf("Red light on\n");
            sleep(cycle_time);
            red = 0;
            yellow = 1;
            green = 0;
        }

        // Yellow light
        else if (yellow == 1) {
            printf("Yellow light on\n");
            sleep(cycle_time);
            yellow = 0;
            green = 1;
        }

        // Green light
        else if (green == 1) {
            printf("Green light on\n");
            sleep(cycle_time);
            green = 0;
            yellow = 1;
        }

        // Cycle complete
        else {
            printf("Cycle complete\n");
            counter = 0;
            red = 1;
        }
    }

    return 0;
}