//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3
#define LIGHT_CHANGE_INTERVAL 5

// Define the state of the traffic lights
int light_state = RED_LIGHT;
// Define the state of the pedestrian lights
int pedestrian_state = PEDESTRIAN_LIGHT;

// Function to print the current state of the traffic lights
void print_traffic_lights() {
    switch(light_state) {
        case RED_LIGHT:
            printf("Red light\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow light\n");
            break;
        case GREEN_LIGHT:
            printf("Green light\n");
            break;
        default:
            printf("Invalid light state\n");
            break;
    }
}

// Function to print the current state of the pedestrian lights
void print_pedestrian_lights() {
    switch(pedestrian_state) {
        case PEDESTRIAN_LIGHT:
            printf("Pedestrian light\n");
            break;
        default:
            printf("Invalid pedestrian light state\n");
            break;
    }
}

// Function to change the state of the traffic lights
void change_traffic_lights() {
    if(light_state == RED_LIGHT) {
        light_state = GREEN_LIGHT;
    } else if(light_state == GREEN_LIGHT) {
        light_state = YELLOW_LIGHT;
    } else if(light_state == YELLOW_LIGHT) {
        light_state = RED_LIGHT;
    }
}

// Function to change the state of the pedestrian lights
void change_pedestrian_lights() {
    if(pedestrian_state == PEDESTRIAN_LIGHT) {
        pedestrian_state = 0;
    } else {
        pedestrian_state = PEDESTRIAN_LIGHT;
    }
}

// Main function
int main() {
    srand(time(NULL));
    int random_number;

    // Initialize the traffic lights
    light_state = RED_LIGHT;

    // Initialize the pedestrian lights
    pedestrian_state = PEDESTRIAN_LIGHT;

    // Loop until the user presses Ctrl+C
    while(1) {
        // Print the current state of the traffic lights
        print_traffic_lights();

        // Print the current state of the pedestrian lights
        print_pedestrian_lights();

        // Change the state of the traffic lights
        change_traffic_lights();

        // Change the state of the pedestrian lights
        change_pedestrian_lights();

        // Wait for a random amount of time
        random_number = rand() % LIGHT_CHANGE_INTERVAL + 1;
        sleep(random_number);
    }

    return 0;
}