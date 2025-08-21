//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GREEN 0
#define YELLOW 1
#define RED 2

const char* light_names[] = {"GREEN", "YELLOW", "RED"};

// Function to display the current traffic light status
void display_light(int light) {
    printf("\nCurrent Traffic Light: %s\n", light_names[light]);
}

// Function to simulate the traffic light cycle
void traffic_light_controller() {
    int current_light = GREEN;
    int cycle_count = 0;

    while (1) {
        display_light(current_light);

        switch (current_light) {
            case GREEN:
                printf("Cars can go. Moving to YELLOW...\n");
                sleep(5);  // Green light duration
                current_light = YELLOW;
                break;
            
            case YELLOW:
                printf("Caution! Moving to RED...\n");
                sleep(2);  // Yellow light duration
                current_light = RED;
                break;

            case RED:
                printf("Cars must stop. Moving to GREEN...\n");
                sleep(5);  // Red light duration
                current_light = GREEN;
                break;

            default:
                fprintf(stderr, "Error: Invalid light state!\n");
                exit(1);
        }

        // For each full cycle, increment the cycle count
        cycle_count++;
        if (cycle_count >= 10) {  // Run the cycle 10 times
            printf("\nTraffic light cycle completed for 10 times. Exiting...\n");
            break;
        }
    }
}

int main() {
    printf("Traffic Light Controller Simulation\n");
    printf("====================================\n");
    
    traffic_light_controller();
    
    // Cleanup code if necessary would go here

    return 0;
}