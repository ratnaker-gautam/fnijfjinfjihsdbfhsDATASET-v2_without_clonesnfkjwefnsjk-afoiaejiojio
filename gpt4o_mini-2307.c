//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define RED_TIME 10
#define GREEN_TIME 10
#define YELLOW_TIME 3
#define NUM_CYCLISTS 5

typedef enum {
    RED,
    GREEN,
    YELLOW,
    OFF
} TrafficLightState;

typedef struct {
    int id;
    TrafficLightState state;
} TrafficLight;

void displayTrafficLightState(TrafficLight light) {
    switch (light.state) {
        case RED:
            printf("🚦 Traffic Light %d: RED\n", light.id);
            break;
        case GREEN:
            printf("🚦 Traffic Light %d: GREEN\n", light.id);
            break;
        case YELLOW:
            printf("🚦 Traffic Light %d: YELLOW\n", light.id);
            break;
        case OFF:
            printf("🚦 Traffic Light %d: OFF\n", light.id);
            break;
    }
}

void updateTrafficLight(TrafficLight* light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            sleep(GREEN_TIME);
            break;
        case GREEN:
            light->state = YELLOW;
            sleep(YELLOW_TIME);
            break;
        case YELLOW:
            light->state = RED;
            sleep(RED_TIME);
            break;
        case OFF:
            // Off state - No transition
            break;
    }
}

void simulateTrafficSystem() {
    TrafficLight trafficLights[NUM_CYCLISTS];
    
    // Initialize traffic lights
    for (int i = 0; i < NUM_CYCLISTS; i++) {
        trafficLights[i].id = i + 1;
        trafficLights[i].state = RED;
    }

    // Start simulation
    while (1) {
        for (int i = 0; i < NUM_CYCLISTS; i++) {
            displayTrafficLightState(trafficLights[i]);
            updateTrafficLight(&trafficLights[i]);
            // Simulate random deviations in cyclist count
            if (rand() % 3 == 0) {
                printf("🛴 Cyclist detected at Traffic Light %d! Reacting...\n", trafficLights[i].id);
            }
        }
        printf("---------------------------------------------------\n");
        sleep(1);  // Irregular heartbeat for cyberpunk ambiance
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    printf("Welcome to the Neon-City Traffic Light Control System!\n");
    simulateTrafficSystem();
    return 0;
}