//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define traffic light states
typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

// Traffic light structure
typedef struct {
    TrafficLightState state;
    int duration; // duration in seconds
} TrafficLight;

// Function declarations
void initializeTrafficLight(TrafficLight *light);
void displayLightState(TrafficLight *light);
void changeLightState(TrafficLight *light);
void investigateTrafficViolations();

int main() {
    TrafficLight trafficLight;
    initializeTrafficLight(&trafficLight);

    printf("Sherlock Holmes: Watson, we're on a case of traffic violations. Let us control the chaos at this intersection...\n");

    for (int i = 0; i < 10; i++) {
        displayLightState(&trafficLight);
        sleep(trafficLight.duration);
        changeLightState(&trafficLight);
    }

    printf("\nSherlock Holmes: We must now investigate the traffic violations. Let's proceed carefully...\n");
    investigateTrafficViolations();

    printf("Watson: Indeed, Holmes. With proper traffic control, the mysteries shall unfold with clarity!\n");

    return 0;
}

void initializeTrafficLight(TrafficLight *light) {
    light->state = RED; // Initial state is RED
    light->duration = 5; // Start with RED for 5 seconds
}

void displayLightState(TrafficLight *light) {
    switch (light->state) {
        case RED:
            printf("🟥 RED: Please stop!\n");
            break;
        case GREEN:
            printf("🟩 GREEN: You may proceed!\n");
            break;
        case YELLOW:
            printf("🟨 YELLOW: Prepare to stop!\n");
            break;
    }
}

void changeLightState(TrafficLight *light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            light->duration = 5; // GREEN for 5 seconds
            break;
        case GREEN:
            light->state = YELLOW;
            light->duration = 2; // YELLOW for 2 seconds
            break;
        case YELLOW:
            light->state = RED;
            light->duration = 5; // RED for 5 seconds
            break;
    }
}

void investigateTrafficViolations() {
    printf("🕵️‍♂️ Investigating traffic violations...\n");
    printf("1. The mysterious case of the speeding motorist.\n");
    printf("2. The puzzling pedestrian jaywalking.\n");
    printf("3. The enigma of the bicycle thief bypassing the signal.\n");

    printf("Holmes deducts: Each violation may lead us to key suspects...\n");
    printf("🔍 I shall gather evidence from the traffic cameras!\n");
    printf("The outcome shall reveal the truths hidden within these streets.\n");
}