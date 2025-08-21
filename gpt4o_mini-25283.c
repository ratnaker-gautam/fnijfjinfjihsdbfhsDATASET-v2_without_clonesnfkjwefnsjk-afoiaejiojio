//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define constants for the traffic light states
#define RED 0
#define GREEN 1
#define YELLOW 2

// Function to display lights based on the current state
void displayLight(int state) {
    system("clear"); // Clear the terminal for updating the lights
    switch(state) {
        case RED:
            printf("        [ ]\n");
            printf("   *    [R]    *\n");
            printf("        [ ]\n");
            printf(" Stop! It's Red!\n");
            break;
        case GREEN:
            printf("        [ ]\n");
            printf("   *    [G]    *\n");
            printf("        [ ]\n");
            printf(" Go! It's Green!\n");
            break;
        case YELLOW:
            printf("        [ ]\n");
            printf("   *    [Y]    *\n");
            printf("        [ ]\n");
            printf(" Caution! It's Yellow!\n");
            break;
        default:
            printf("Invalid State!\n");
            break;
    }
}

// Function to run the traffic light cycle
void runTrafficLight() {
    while (1) {
        displayLight(RED);
        sleep(3); // Red for 3 seconds
        
        displayLight(GREEN);
        sleep(5); // Green for 5 seconds

        displayLight(YELLOW);
        sleep(2); // Yellow for 2 seconds
    }
}

int main() {
    printf(" Welcome to the Funky Traffic Light Controller! 🚦\n");
    printf(" Press Ctrl+C to stop the simulation at any time.\n\n");
    
    runTrafficLight(); // Start the traffic light simulation

    return 0; // End of the program. All good!
}