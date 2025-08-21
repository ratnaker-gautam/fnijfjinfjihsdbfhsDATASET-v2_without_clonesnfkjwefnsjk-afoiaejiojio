//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>

#define RED 0
#define GREEN 1
#define YELLOW 2

int main() {
    printf("Get ready for the most awesome traffic light controller ever!\n");

    // Set up the traffic light
    int light = RED;
    int time = 30;

    // Main loop
    while (1) {
        // Display the current light
        switch (light) {
            case RED:
                printf("R ");
                break;
            case GREEN:
                printf("G ");
                break;
            case YELLOW:
                printf("Y ");
                break;
        }

        // Wait for the timer to expire
        struct timeval tv;
        tv.tv_sec = 0;
        tv.tv_usec = time * 1000;
        select(0, NULL, NULL, NULL, &tv);

        // Change the light
        light = (light + 1) % 3;

        // Adjust the timer
        if (light == RED) {
            time = 30;
        } else if (light == GREEN) {
            time = 20;
        } else {
            time = 5;
        }
    }

    return 0;
}