//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: post-apocalyptic
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

#define RED_DURATION 10
#define YELLOW_DURATION 3
#define GREEN_DURATION 7
#define POST_APOCALYPTIC_MODE 1

typedef enum {
    RED,
    YELLOW,
    GREEN,
    BROKEN
} TrafficLightState;

void displayLight(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("🚦 RED LIGHT! Vehicles must stop. \n");
            break;
        case YELLOW:
            printf("🚦 YELLOW LIGHT! Prepare to stop. \n");
            break;
        case GREEN:
            printf("🚦 GREEN LIGHT! You may proceed. \n");
            break;
        case BROKEN:
            printf("🚦 LIGHT IS MALFUNCTIONING! Proceed with caution. \n");
            break;
        default:
            printf("Unknown light state! \n");
            break;
    }
}

void simulateTrafficLight() {
    TrafficLightState currentState = RED;

    while (1) {
        switch (currentState) {
            case RED:
                displayLight(RED);
                sleep(RED_DURATION);
                currentState = GREEN; // Move to GREEN after RED
                break;
                
            case GREEN:
                displayLight(GREEN);
                sleep(GREEN_DURATION);
                currentState = YELLOW; // Move to YELLOW after GREEN
                break;
                
            case YELLOW:
                displayLight(YELLOW);
                sleep(YELLOW_DURATION);
                currentState = RED; // Move back to RED after YELLOW
                break;
                
            case BROKEN:
                displayLight(BROKEN);
                sleep(5); // Brief wait if BROKEN
                currentState = (rand() % 2 == 0) ? RED : GREEN; // Random restore
                break;
        }
        
        // Randomly simulate malfunctions in post-apocalyptic world
        if (rand() % 20 < 2) { // 10% chance of malfunction
            currentState = BROKEN;
        }
    }
}

int main() {
    printf("🚧 Welcome to the Post-Apocalyptic Traffic System 🚧\n");
    printf("⚠️ Survival is key in these dark times! ⚠️\n");
    srand(time(NULL)); // Seed random number generator

    simulateTrafficLight();

    return 0;
}