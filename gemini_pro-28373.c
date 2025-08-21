//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the road and traffic light states
enum road_state {
    GREEN,
    YELLOW,
    RED
};

enum traffic_light_state {
    STOP,
    GO
};

// Define the car and traffic light structures
struct car {
    int id;
    int speed;
    int position;
    enum traffic_light_state state;
};

struct traffic_light {
    int id;
    enum road_state state;
    int time_remaining;
};

// Define the road and traffic light arrays
struct car cars[100];
struct traffic_light traffic_lights[10];

// Initialize the road and traffic light arrays
void initialize_road() {
    for (int i = 0; i < 100; i++) {
        cars[i].id = i;
        cars[i].speed = rand() % 10 + 1;
        cars[i].position = 0;
        cars[i].state = STOP;
    }

    for (int i = 0; i < 10; i++) {
        traffic_lights[i].id = i;
        traffic_lights[i].state = GREEN;
        traffic_lights[i].time_remaining = 10;
    }
}

// Update the road and traffic light states
void update_road() {
    // Update the car positions
    for (int i = 0; i < 100; i++) {
        if (cars[i].state == GO) {
            cars[i].position += cars[i].speed;
        }
    }

    // Update the traffic light states
    for (int i = 0; i < 10; i++) {
        if (traffic_lights[i].time_remaining == 0) {
            switch (traffic_lights[i].state) {
            case GREEN:
                traffic_lights[i].state = YELLOW;
                traffic_lights[i].time_remaining = 3;
                break;
            case YELLOW:
                traffic_lights[i].state = RED;
                traffic_lights[i].time_remaining = 10;
                break;
            case RED:
                traffic_lights[i].state = GREEN;
                traffic_lights[i].time_remaining = 10;
                break;
            }
        } else {
            traffic_lights[i].time_remaining--;
        }
    }

    // Update the car states
    for (int i = 0; i < 100; i++) {
        if (cars[i].position >= 100) {
            cars[i].state = STOP;
        } else {
            for (int j = 0; j < 10; j++) {
                if (cars[i].position == traffic_lights[j].id && traffic_lights[j].state == RED) {
                    cars[i].state = STOP;
                } else {
                    cars[i].state = GO;
                }
            }
        }
    }
}

// Print the road and traffic light states
void print_road() {
    // Print the road
    for (int i = 0; i < 100; i++) {
        printf("%d", cars[i].position);
    }
    printf("\n");

    // Print the traffic lights
    for (int i = 0; i < 10; i++) {
        printf("%d", traffic_lights[i].state);
    }
    printf("\n");
}

// Main function
int main() {
    // Initialize the road and traffic lights
    initialize_road();

    // Update the road and traffic light states
    for (int i = 0; i < 1000; i++) {
        update_road();
    }

    // Print the road and traffic light states
    print_road();

    return 0;
}