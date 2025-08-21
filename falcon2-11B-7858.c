//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL)); // Seed the random number generator

    // Define the colors of the traffic lights
    char* green = "\\033[0;32m";
    char* yellow = "\\033[0;33m";
    char* red = "\\033[0;31m";

    // Define the directions of the traffic lights
    char* left = "\\033[2;31m";
    char* right = "\\033[2;32m";

    // Define the durations of the traffic light states
    int greenDuration = 20;
    int yellowDuration = 5;
    int redDuration = 20;

    int currentState = 0; // 0 = green, 1 = yellow, 2 = red

    while (1) {
        // Print the current state of the traffic light
        printf("%s%s%s\n", green, left, "\\033[0m"); // Green light with left arrow

        // Wait for the green duration
        sleep(greenDuration);

        // Print the current state of the traffic light
        printf("%s%s%s\n", yellow, right, "\\033[0m"); // Yellow light with right arrow

        // Wait for the yellow duration
        sleep(yellowDuration);

        // Print the current state of the traffic light
        printf("%s%s%s\n", red, right, "\\033[0m"); // Red light with right arrow

        // Wait for the red duration
        sleep(redDuration);

        // Print the current state of the traffic light
        printf("%s%s%s\n", green, left, "\\033[0m"); // Green light with left arrow

        // Wait for the green duration
        sleep(greenDuration);

        // Print the current state of the traffic light
        printf("%s%s%s\n", yellow, right, "\\033[0m"); // Yellow light with right arrow

        // Wait for the yellow duration
        sleep(yellowDuration);

        // Print the current state of the traffic light
        printf("%s%s%s\n", red, right, "\\033[0m"); // Red light with right arrow

        // Wait for the red duration
        sleep(redDuration);
    }

    return 0;
}