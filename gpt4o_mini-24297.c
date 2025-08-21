//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>

volatile sig_atomic_t running = 1;

void signal_handler(int sig) {
    running = 0;
}

void* traffic_light_controller(void* arg) {
    while (running) {
        // Green Light
        printf("\nTraffic Light: GREEN\n");
        sleep(5);  // Green light for 5 seconds

        // Yellow Light
        printf("\nTraffic Light: YELLOW\n");
        sleep(2);  // Yellow light for 2 seconds

        // Red Light
        printf("\nTraffic Light: RED\n");
        sleep(5);  // Red light for 5 seconds

        // Optional: Add blinking effect for Red light duration
        for (int blink = 0; blink < 5; blink++) {
            printf("\rTraffic Light: RED %s", blink % 2 == 0 ? "ON" : "OFF");
            fflush(stdout);
            sleep(1);
        }
        
        printf("\rTraffic Light: RED ON\n"); // Ensure it ends in ON state
    }
    return NULL;
}

int main() {
    signal(SIGINT, signal_handler);  // Register signal handler for graceful exit

    pthread_t traffic_light_thread;
    if (pthread_create(&traffic_light_thread, NULL, traffic_light_controller, NULL)) {
        fprintf(stderr, "Error creating thread\n");
        return 1;
    }

    while (running) {
        printf("Press Ctrl+C to stop the traffic light simulation.\n");
        sleep(10);  // Main thread sleeps and keeps the program running
    }

    // Wait for the traffic light controller thread to finish
    if (pthread_join(traffic_light_thread, NULL)) {
        fprintf(stderr, "Error joining thread\n");
        return 1;
    }

    printf("\nTraffic light simulation ended.\n");
    return 0;
}