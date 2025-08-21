//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#define GREEN_LIGHT_DURATION 5
#define YELLOW_LIGHT_DURATION 2
#define RED_LIGHT_DURATION 5
#define PEDESTRIAN_WAIT_TIME 7

volatile sig_atomic_t stop;

void handle_sigint(int sig) {
    stop = 1;
}

void display_traffic_light(const char *light) {
    if (light == "GREEN") {
        printf("\n\t   GREEN LIGHT  ");
    } else if (light == "YELLOW") {
        printf("\n\t   YELLOW LIGHT ");
    } else {
        printf("\n\t    RED LIGHT   ");
    }
    
    printf("\n\t---------------\n");
    fflush(stdout);
}

void traffic_light_cycle() {
    while (!stop) {
        // Green Light
        display_traffic_light("GREEN");
        sleep(GREEN_LIGHT_DURATION);

        // Yellow Light
        display_traffic_light("YELLOW");
        sleep(YELLOW_LIGHT_DURATION);

        // Red Light
        display_traffic_light("RED");
        sleep(RED_LIGHT_DURATION);
    }
}

void pedestrian_signal() {
    while (!stop) {
        printf("\n\n[PEDESTRIAN] WAIT FOR GREEN LIGHT...\n");
        sleep(PEDESTRIAN_WAIT_TIME);
        printf("[PEDESTRIAN] Now You Can Cross The Road!\n");
        sleep(5); // Time to cross the road
        printf("[PEDESTRIAN] Cross Completed!\n\n");
    }
}

int main() {
    // Signal handling for graceful termination
    signal(SIGINT, handle_sigint);

    printf("Traffic Light Controller Simulation\n");
    printf("Press Ctrl+C to stop.\n");

    // Create the traffic light cycle thread
    if (fork() == 0) {
        traffic_light_cycle();
        exit(0);
    }

    // Create the pedestrian signal process
    pedestrian_signal();

    printf("Traffic Light System Exiting...\n");
    return 0;
}