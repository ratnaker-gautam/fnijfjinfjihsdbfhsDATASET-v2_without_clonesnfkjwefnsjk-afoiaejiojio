//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of cars allowed in the intersection
#define MAX_CARS 10

// Define the maximum time allowed for each light
#define MAX_LIGHT_TIME 10

// Define the colors of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

int main() {
    // Initialize the traffic light
    int trafficLight = GREEN;

    // Initialize the number of cars in the intersection
    int cars = 0;

    // Initialize the time remaining for the current light
    int timeRemaining = MAX_LIGHT_TIME;

    // Initialize the seed for the random number generator
    srand(time(NULL));

    // Loop until the user decides to quit
    while (1) {
        // Print the current traffic light
        printf("The traffic light is %s.\n", trafficLight == RED? "red" : trafficLight == YELLOW? "yellow" : "green");

        // Print the number of cars in the intersection
        printf("There are %d cars in the intersection.\n", cars);

        // Print the time remaining for the current light
        printf("The current light will change in %d seconds.\n", timeRemaining);

        // Wait for a random amount of time between 0 and 1 second
        usleep(rand() % 1000000);

        // Decrement the time remaining for the current light
        if (timeRemaining > 0) {
            timeRemaining--;
        }

        // If the time for the current light has expired, change the light
        if (timeRemaining == 0) {
            // If there are no cars in the intersection, stay green
            if (cars == 0) {
                trafficLight = GREEN;
            } else {
                // Otherwise, change to red
                trafficLight = RED;
            }

            // Reset the time remaining for the new light
            timeRemaining = MAX_LIGHT_TIME;
        }

        // If the light is green and there are no cars in the intersection, allow a car to enter
        if (trafficLight == GREEN && cars == 0) {
            cars++;
            printf("A car has entered the intersection.\n");
        }

        // If the light is red and there are cars in the intersection, remove a car
        if (trafficLight == RED && cars > 0) {
            cars--;
            printf("A car has left the intersection.\n");
        }

        // Check if the maximum number of cars has been reached
        if (cars >= MAX_CARS) {
            printf("The intersection is full. Please wait.\n");
        }

        // Check if the user wants to quit
        if (getchar() == 'q') {
            break;
        }
    }

    return 0;
}