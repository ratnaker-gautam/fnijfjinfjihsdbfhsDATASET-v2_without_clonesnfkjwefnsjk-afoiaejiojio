//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum { GREEN, YELLOW, RED } LightColor;

void displayLight(LightColor color) {
    switch (color) {
        case GREEN:
            printf("\n*** GREEN LIGHT! Go, Go, Go! ***\n");
            break;
        case YELLOW:
            printf("\n*** YELLOW LIGHT! Get Ready to Stop! ***\n");
            break;
        case RED:
            printf("\n*** RED LIGHT! Please Stop and Wait! ***\n");
            break;
    }
    printf("Stay Safe! 🚦\n");
}

void trafficLightController() {
    LightColor currentLight = GREEN;
    
    while (1) {
        displayLight(currentLight);
        
        switch (currentLight) {
            case GREEN:
                sleep(5); // Green for 5 seconds
                currentLight = YELLOW;
                break;
            case YELLOW:
                sleep(2); // Yellow for 2 seconds
                currentLight = RED;
                break;
            case RED:
                sleep(5); // Red for 5 seconds
                currentLight = GREEN;
                break;
        }
    }
}

int main() {
    printf("🚦 Traffic Light Controller is starting! 🚦\n");
    printf("Stay tuned for the colorful traffic lights! 🎨\n");
    trafficLightController();
    return 0;
}