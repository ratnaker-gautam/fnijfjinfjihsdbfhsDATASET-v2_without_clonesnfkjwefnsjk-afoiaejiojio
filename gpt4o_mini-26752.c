//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>  // for sleep
#include <string.h>

#define RED_DURATION 5
#define YELLOW_DURATION 2
#define GREEN_DURATION 5
#define CROSSWALK_DURATION 3

typedef enum {
    RED,
    YELLOW,
    GREEN,
    WAITING,
    CROSSWALK
} TrafficLightState;

void printTrafficLightState(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("\033[31mRED\033[0m\n");
            break;
        case YELLOW:
            printf("\033[33mYELLOW\033[0m\n");
            break;
        case GREEN:
            printf("\033[32mGREEN\033[0m\n");
            break;
        case WAITING:
            printf("WAITING (for pedestrian)\n");
            break;
        case CROSSWALK:
            printf("\033[34mCROSSWALK OPEN\033[0m\n");
            break;
    }
}

void trafficLightCycle() {
    TrafficLightState currentState = RED;

    while (1) {
        switch (currentState) {
            case RED:
                printTrafficLightState(RED);
                sleep(RED_DURATION);
                currentState = GREEN; // Transition to GREEN
                break;

            case GREEN:
                printTrafficLightState(GREEN);
                sleep(GREEN_DURATION);
                currentState = YELLOW; // Transition to YELLOW
                break;

            case YELLOW:
                printTrafficLightState(YELLOW);
                sleep(YELLOW_DURATION);
                currentState = RED; // Transition to RED
                break;

            case WAITING:
                printTrafficLightState(WAITING);
                sleep(2); // Wait for a while
                currentState = CROSSWALK; // Transition to CROSSWALK
                break;

            case CROSSWALK:
                printTrafficLightState(CROSSWALK);
                sleep(CROSSWALK_DURATION);
                currentState = RED; // All done, go back to RED
                break;
        }
    }
}

void pedestrianRequest() {
    char input[10];
    while (1) {
        printf("Press 'p' to request a crosswalk, or 'q' to quit: ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "p\n") == 0) {
            printf("Pedestrian has requested a crossing\n");
            // Simulate a pause for the traffic light to change
            printf("Changing traffic light...\n");
            trafficLightCycle();
            // Set the state to WAITING
            trafficLightCycle();
        } else if (strcmp(input, "q\n") == 0) {
            printf("Exiting program...\n");
            exit(0);
        } else {
            printf("Invalid input. Please try again.\n");
        }
    }
}

int main() {
    printf("Traffic Light Controller Simulation\n");
    printf("===================================\n");
    
    // Create a fork to run the traffic light in the background
    if (fork() == 0) {
        trafficLightCycle();
    }

    // Run the pedestrian request function in the foreground
    pedestrianRequest();

    return 0;
}