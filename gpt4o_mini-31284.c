//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>

volatile sig_atomic_t keepRunning = 1;

void intHandler(int dummy) {
    keepRunning = 0;
}

void* trafficLight(void* arg) {
    while (keepRunning) {
        // Red light
        printf("\n\n🚦 RED LIGHT! 🚦\n");
        printf("Stop all cars! Waiting for 5 seconds...\n");
        sleep(5);

        // Green light
        printf("\n\n💚 GREEN LIGHT! 💚\n");
        printf("All clear, go ahead! Waiting for 5 seconds...\n");
        sleep(5);
        
        // Yellow light
        printf("\n\n💛 YELLOW LIGHT! 💛\n");
        printf("Caution! Prepare to stop. Waiting for 3 seconds...\n");
        sleep(3);
        
        printf("Cycle complete! Starting over...\n");
    }
    
    return NULL;
}

void displayInstructions() {
    printf("Traffic Light Controller Simulation\n");
    printf("Press Ctrl+C to stop the simulation.\n");
}

int main() {
    signal(SIGINT, intHandler); // Handle Ctrl+C gracefully

    pthread_t trafficLightThread;

    displayInstructions();

    // Create a thread for the traffic light
    if (pthread_create(&trafficLightThread, NULL, trafficLight, NULL)) {
        fprintf(stderr, "Error creating thread\n");
        return 1;
    }

    // Wait for the thread to finish (which it won't in this example)
    pthread_join(trafficLightThread, NULL);

    printf("\nTraffic Light Simulation stopped. Safe travels!\n");
    return 0;
}