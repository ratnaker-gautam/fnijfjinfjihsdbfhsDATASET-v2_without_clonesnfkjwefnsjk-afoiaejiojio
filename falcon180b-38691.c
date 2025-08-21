//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the time intervals for each light
#define RED_LIGHT_SEC 15
#define YELLOW_LIGHT_SEC 5
#define GREEN_LIGHT_SEC 30

// Define the light states
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

// Initialize the light state
int light_state = RED_LIGHT;

// Function to change the light state
void change_light() {
    if (light_state == RED_LIGHT) {
        light_state = YELLOW_LIGHT;
    } else if (light_state == YELLOW_LIGHT) {
        light_state = GREEN_LIGHT;
    } else if (light_state == GREEN_LIGHT) {
        light_state = RED_LIGHT;
    }
}

// Function to display the current light state
void display_light() {
    if (light_state == RED_LIGHT) {
        printf("R");
    } else if (light_state == YELLOW_LIGHT) {
        printf("Y");
    } else if (light_state == GREEN_LIGHT) {
        printf("G");
    }
}

// Main function for the traffic light controller
int main() {
    srand(time(NULL)); // Seed the random number generator with the current time
    
    while (1) {
        printf("Current light state: ");
        display_light();
        printf("\n");
        
        // Change the light state randomly
        int rand_num = rand() % 3;
        if (rand_num == 0) {
            change_light();
        }
        
        // Wait for the appropriate time interval
        switch (light_state) {
            case RED_LIGHT:
                sleep(RED_LIGHT_SEC);
                break;
            case YELLOW_LIGHT:
                sleep(YELLOW_LIGHT_SEC);
                break;
            case GREEN_LIGHT:
                sleep(GREEN_LIGHT_SEC);
                break;
        }
    }
    
    return 0;
}