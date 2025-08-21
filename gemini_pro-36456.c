//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state (in seconds)
#define RED_DURATION 10
#define YELLOW_DURATION 5
#define GREEN_DURATION 15

// Define the traffic light colors
#define RED_COLOR "\033[31m"
#define YELLOW_COLOR "\033[33m"
#define GREEN_COLOR "\033[32m"
#define RESET_COLOR "\033[0m"

// Define the traffic light positions
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Define the traffic light directions
#define STRAIGHT 0
#define LEFT 1
#define RIGHT 2

// Define the traffic light states of mind
#define BORED 0
#define ANGRY 1
#define HAPPY 2

// Define the traffic light's favorite jokes
#define JOKE_1 "Why did the traffic light get a speeding ticket? Because it ran a red light!"
#define JOKE_2 "What do you call a traffic light that's always getting into trouble? A rebel light!"
#define JOKE_3 "What do you call a traffic light that's always telling jokes? A comedian light!"

// Create a traffic light data structure
typedef struct {
    int state;
    int duration;
    char *color;
} TrafficLight;

// Create a traffic light controller data structure
typedef struct {
    TrafficLight lights[4];
    int current_light;
    int current_direction;
    int state_of_mind;
} TrafficLightController;

// Initialize the traffic light controller
void init_traffic_light_controller(TrafficLightController *controller) {
    // Initialize the traffic lights
    for (int i = 0; i < 4; i++) {
        controller->lights[i].state = RED;
        controller->lights[i].duration = RED_DURATION;
        controller->lights[i].color = RED_COLOR;
    }

    // Set the current light to the north light
    controller->current_light = NORTH;

    // Set the current direction to straight
    controller->current_direction = STRAIGHT;

    // Set the state of mind to bored
    controller->state_of_mind = BORED;
}

// Update the traffic light controller
void update_traffic_light_controller(TrafficLightController *controller) {
    // Update the current light's state
    controller->lights[controller->current_light].state = (controller->lights[controller->current_light].state + 1) % 3;

    // Update the current light's duration
    controller->lights[controller->current_light].duration--;

    // Update the current light's color
    switch (controller->lights[controller->current_light].state) {
        case RED:
            controller->lights[controller->current_light].color = RED_COLOR;
            break;
        case YELLOW:
            controller->lights[controller->current_light].color = YELLOW_COLOR;
            break;
        case GREEN:
            controller->lights[controller->current_light].color = GREEN_COLOR;
            break;
    }

    // Update the current light
    controller->current_light = (controller->current_light + 1) % 4;

    // Update the current direction
    controller->current_direction = (controller->current_direction + 1) % 3;

    // Update the state of mind
    switch (controller->state_of_mind) {
        case BORED:
            if (rand() % 10 == 0) {
                controller->state_of_mind = ANGRY;
            }
            break;
        case ANGRY:
            if (rand() % 10 == 0) {
                controller->state_of_mind = HAPPY;
            }
            break;
        case HAPPY:
            if (rand() % 10 == 0) {
                controller->state_of_mind = BORED;
            }
            break;
    }
}

// Display the traffic light controller
void display_traffic_light_controller(TrafficLightController *controller) {
    // Clear the screen
    system("clear");

    // Display the traffic lights
    for (int i = 0; i < 4; i++) {
        printf("%s", controller->lights[i].color);
        printf("   ");
    }
    printf(RESET_COLOR);
    printf("\n");

    // Display the current light
    printf("Current light: %s\n", controller->lights[controller->current_light].color);

    // Display the current direction
    printf("Current direction: ");
    switch (controller->current_direction) {
        case STRAIGHT:
            printf("Straight\n");
            break;
        case LEFT:
            printf("Left\n");
            break;
        case RIGHT:
            printf("Right\n");
            break;
    }

    // Display the state of mind
    printf("State of mind: ");
    switch (controller->state_of_mind) {
        case BORED:
            printf("Bored\n");
            break;
        case ANGRY:
            printf("Angry\n");
            break;
        case HAPPY:
            printf("Happy\n");
            break;
    }

    // Display a joke
    switch (controller->state_of_mind) {
        case BORED:
            printf("Joke: %s\n", JOKE_1);
            break;
        case ANGRY:
            printf("Joke: %s\n", JOKE_2);
            break;
        case HAPPY:
            printf("Joke: %s\n", JOKE_3);
            break;
    }
}

// Main function
int main() {
    // Create a traffic light controller
    TrafficLightController controller;

    // Initialize the traffic light controller
    init_traffic_light_controller(&controller);

    // Update the traffic light controller
    while (1) {
        update_traffic_light_controller(&controller);

        // Display the traffic light controller
        display_traffic_light_controller(&controller);

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}