//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#define RED_DURATION 30
#define GREEN_DURATION 25
#define YELLOW_DURATION 5

volatile sig_atomic_t keepRunning = 1;

void handle_signal(int signal) {
    if (signal == SIGINT) {
        keepRunning = 0;
    }
}

void print_traffic_light(int light) {
    switch (light) {
        case 0:
            printf("\rTraffic Light: RED   \n");
            break;
        case 1:
            printf("\rTraffic Light: GREEN \n");
            break;
        case 2:
            printf("\rTraffic Light: YELLOW\n");
            break;
        default:
            break;
    }
    fflush(stdout);
}

void simulate_traffic_light() {
    while (keepRunning) {
        print_traffic_light(0);
        sleep(RED_DURATION); // Red light duration

        print_traffic_light(1);
        sleep(GREEN_DURATION); // Green light duration

        print_traffic_light(2);
        sleep(YELLOW_DURATION); // Yellow light duration
    }
}

void pedestrian_crossing() {
    printf("\nPedestrian requested to cross. Stopping traffic!\n");
    print_traffic_light(0); // Set to red for pedestrians
    sleep(RED_DURATION); // Allow pedestrians to cross
}

int main() {
    signal(SIGINT, handle_signal);
    
    printf("Traffic Light Controller\n");
    printf("Press Ctrl+C to stop the program.\n");

    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process to simulate pedestrian requests
        while (keepRunning) {
            sleep(15); // Simulate random pedestrian requests
            pedestrian_crossing();
        }
        exit(0);
    } else {
        // Parent process: Control the traffic light
        simulate_traffic_light();

        // Wait for the child process to complete
        wait(NULL);
    }
    
    printf("Traffic Light Controller stopped gracefully.\n");
    return 0;
}