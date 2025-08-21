//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Define the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each traffic light state in seconds
#define RED_DURATION 10
#define YELLOW_DURATION 5
#define GREEN_DURATION 15

// Define the maximum number of cycles before the program exits
#define MAX_CYCLES 10

int main() {
    int state = RED; // Initialize the traffic light state to red
    int cycles = 0; // Initialize the number of cycles to zero

    while (cycles < MAX_CYCLES) {
        // Print the current traffic light state
        printf("The traffic light is currently %s\n", state == RED? "red" : state == YELLOW? "yellow" : "green");

        // Wait for the appropriate duration depending on the current state
        switch(state) {
            case RED:
                sleep(RED_DURATION);
                break;
            case YELLOW:
                sleep(YELLOW_DURATION);
                break;
            case GREEN:
                sleep(GREEN_DURATION);
                break;
        }

        // Change to the next traffic light state
        state = (state + 1) % 3;

        // Increment the number of cycles
        cycles++;
    }

    // Print a message indicating the program has finished
    printf("The traffic light controller has finished after %d cycles.\n", cycles);

    return 0;
}