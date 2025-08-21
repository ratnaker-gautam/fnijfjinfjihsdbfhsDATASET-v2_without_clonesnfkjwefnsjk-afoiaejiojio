//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

static int red_light_duration = 5;
static int yellow_light_duration = 2;
static int green_light_duration = 3;

static int current_light = 0; // 0 for red, 1 for yellow, 2 for green

void handle_SIGINT(int signum)
{
    printf("\nExiting traffic light controller...\n");
    exit(0);
}

void display_light(int light)
{
    switch (light)
    {
    case 0: // red light
        printf("\033[31mRED\033[0m       ");
        break;
    case 1: // yellow light
        printf("\033[33mYELLOW\033[0m     ");
        break;
    case 2: // green light
        printf("\033[32mGREEN\033[0m     ");
        break;
    }
}

void control_traffic_light()
{
    while (1)
    {
        // Display the current light
        display_light(current_light);

        // Wait for the light to turn off
        sleep(current_light == 0 ? red_light_duration : (current_light == 1 ? yellow_light_duration : green_light_duration));

        // Update the current light
        current_light = (current_light + 1) % 3;
    }
}

int main()
{
    // Register the signal handler for SIGINT
    signal(SIGINT, handle_SIGINT);

    // Control the traffic light
    control_traffic_light();

    return 0;
}