//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define RED_DURATION 7
#define YELLOW_DURATION 2
#define GREEN_DURATION 5
#define PEDESTRIAN_TIME 10

void displayLights(int red, int yellow, int green) {
    if (red) {
        printf("\n\t--- RED LIGHT ---\n");
    }
    if (yellow) {
        printf("\n\t--- YELLOW LIGHT ---\n");
    }
    if (green) {
        printf("\n\t--- GREEN LIGHT ---\n");
    }
    printf("=========================\n\n");
}

void pedestrianCountdown(int seconds) {
    printf("Pedestrian Walk Time: %d seconds\n", seconds);
    for (int i = seconds; i > 0; i--) {
        printf("Pedestrians, time remaining: %d\n", i);
        sleep(1);
    }
    printf("Pedestrian time finished.\n");
}

void trafficLightController() {
    while (1) {
        // RED LIGHT
        displayLights(1, 0, 0);
        sleep(RED_DURATION);
        
        // YELLOW LIGHT
        displayLights(0, 1, 0);
        sleep(YELLOW_DURATION);
        
        // GREEN LIGHT
        displayLights(0, 0, 1);
        
        printf("Traffic light is GREEN! Cars can go!\n");
        sleep(GREEN_DURATION);
        
        pedestrianCountdown(PEDESTRIAN_TIME);
    }
}

int main() {
    printf("🚦 Traffic Light Controller Starting! 🚦\n");
    trafficLightController();
    return 0;
}