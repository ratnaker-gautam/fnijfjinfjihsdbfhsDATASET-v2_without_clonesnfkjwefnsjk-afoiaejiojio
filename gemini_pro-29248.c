//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

// Macros for the light colors.
#define RED     0
#define YELLOW  1
#define GREEN   2

// Macros for the light durations.
#define RED_DURATION    20
#define YELLOW_DURATION  5
#define GREEN_DURATION  20

// Function to change the light color.
void change_light(int color)
{
    // Print the new color to the console.
    printf("Light color: ");
    switch (color) {
        case RED:
            printf("Red\n");
            break;
        case YELLOW:
            printf("Yellow\n");
            break;
        case GREEN:
            printf("Green\n");
            break;
        default:
            printf("Unknown color\n");
            break;
    }

    // Update the hardware to change the light color.
    // ...

    // Wait for the specified duration.
    sleep(color == RED ? RED_DURATION : (color == YELLOW ? YELLOW_DURATION : GREEN_DURATION));
}

// Function to handle the SIGINT signal.
void handle_SIGINT(int signal)
{
    // Stop the traffic light controller.
    printf("Traffic light controller stopped.\n");
    exit(0);
}

// Main function.
int main(int argc, char **argv)
{
    // Register the SIGINT signal handler.
    signal(SIGINT, handle_SIGINT);

    // Start the traffic light controller.
    printf("Traffic light controller started.\n");

    // Loop forever, changing the light color every cycle.
    while (1) {
        change_light(RED);
        change_light(YELLOW);
        change_light(GREEN);
    }

    return 0;
}