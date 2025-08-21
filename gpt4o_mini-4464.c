//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

// Define colors for the traffic light 
typedef enum { RED, GREEN, YELLOW } Color;

// The surreal traffic light structure
typedef struct TrafficLight {
    Color color;
    int duration;
    char* name;
} TrafficLight;

// Function to display the traffic light's state
void displayTrafficLight(TrafficLight *light) {
    printf("The traffic light named '%s' is now: ", light->name);
    switch (light->color) {
        case RED:
            printf("🔴 RED - The silence has eyes!\n");
            break;
        case GREEN:
            printf("🟢 GREEN - Go where the dreams seem concrete!\n");
            break;
        case YELLOW:
            printf("🟡 YELLOW - Caution! The thoughts swirl like clouds!\n");
            break;
    }
}

// Function to simulate the traffic light cycle
void* trafficLightCycle(void* arg) {
    TrafficLight* light = (TrafficLight*)arg;
    while(1) {
        // RED light phase
        light->color = RED;
        light->duration = 10 + rand() % 5; // 10 to 14 seconds
        displayTrafficLight(light);
        sleep(light->duration);

        // GREEN light phase
        light->color = GREEN;
        light->duration = 8 + rand() % 7; // 8 to 14 seconds
        displayTrafficLight(light);
        sleep(light->duration);

        // YELLOW light phase
        light->color = YELLOW;
        light->duration = 3; // Fixed duration for yellow
        displayTrafficLight(light);
        sleep(light->duration);
    }

    return NULL;
}

// Function to handle graceful termination
void signalHandler(int signal) {
    printf("\nAh, the ephemeral dance of time has come to a close. The traffic light is fading...\n");
    exit(0);
}

int main() {
    // Set up the random seed
    srand(time(NULL));

    // Set up signal handler for graceful exit
    signal(SIGINT, signalHandler);

    // Create the surreal traffic light
    TrafficLight mysticalLight;
    mysticalLight.name = "Eldritch Beacon";

    // Start the traffic light cycle
    printf("Welcome to the realm of unending colors! The Eldritch Beacon glows...\n");
    trafficLightCycle(&mysticalLight);

    return 0;
}