//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

enum TrafficLightState {
    RED,
    GREEN,
    YELLOW
};

void displayLight(enum TrafficLightState state) {
    switch (state) {
        case RED:
            printf("\033[0;31m"); // Red color
            printf("     ******     \n");
            printf("     *    *     \n");
            printf("     *    *     \n");
            printf("     *    *     \n");
            printf("     ******     \n");
            printf("\033[0m"); // Reset color
            break;
        case GREEN:
            printf("\033[0;32m"); // Green color
            printf("     ******     \n");
            printf("     *    *     \n");
            printf("     *    *     \n");
            printf("     *    *     \n");
            printf("     ******     \n");
            printf("\033[0m"); // Reset color
            break;
        case YELLOW:
            printf("\033[0;33m"); // Yellow color
            printf("     ******     \n");
            printf("     *    *     \n");
            printf("     *    *     \n");
            printf("     *    *     \n");
            printf("     ******     \n");
            printf("\033[0m"); // Reset color
            break;
    }
}

void clearScreen() {
    printf("\033[H\033[J"); // Clear screen
}

void peacefulTrafficLightController() {
    int cycles = 0;
    const int maxCycles = 10; // Number of cycles before stopping

    while (cycles < maxCycles) {
        clearScreen();
        
        // Green light for 5 seconds
        printf("The light is Green, go ahead!\n");
        displayLight(GREEN);
        sleep(5);
        
        clearScreen();
        
        // Yellow light for 2 seconds
        printf("The light is Yellow, prepare to stop!\n");
        displayLight(YELLOW);
        sleep(2);
        
        clearScreen();
        
        // Red light for 5 seconds
        printf("The light is Red, please stop!\n");
        displayLight(RED);
        sleep(5);
        
        cycles++;
    }
    
    clearScreen();
    printf("The traffic light session has ended. Thank you for participating in this peaceful flow.\n");
}

int main() {
    printf("Welcome to the Peaceful Traffic Light Controller.\n");
    printf("Let's enjoy the smooth transitions of lights.\n");
    peacefulTrafficLightController();
    
    return 0;
}