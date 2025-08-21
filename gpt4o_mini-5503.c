//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: active
#include <stdio.h>
#include <unistd.h>
#include <signal.h>

volatile sig_atomic_t keepRunning = 1;

void handle_sigint(int sig) {
    keepRunning = 0;
}

void displayTrafficLight(int red, int yellow, int green) {
    printf("\033[H\033[J"); // Clear the console

    // Traffic Light display with color codes
    if (red) {
        printf("\033[31mRED   \033[0m\n");
    } else {
        printf("RED   \n");
    }

    if (yellow) {
        printf("\033[33mYELLOW\033[0m\n");
    } else {
        printf("YELLOW\n");
    }

    if (green) {
        printf("\033[32mGREEN \033[0m\n");
    } else {
        printf("GREEN \n");
    }
    fflush(stdout);
}

void trafficLightController() {
    int cycle = 0;

    while (keepRunning) {
        switch (cycle % 3) {
            case 0:
                displayTrafficLight(1, 0, 0); // Red
                sleep(5); // Red light stays for 5 seconds
                break;
            case 1:
                displayTrafficLight(0, 1, 0); // Yellow
                sleep(2); // Yellow light stays for 2 seconds
                break;
            case 2:
                displayTrafficLight(0, 0, 1); // Green
                sleep(5); // Green light stays for 5 seconds
                break;
        }
        cycle++;
    }
}

int main() {
    // Setup signal handler for graceful exit
    signal(SIGINT, handle_sigint);
    
    printf("Traffic Light Controller\n");
    printf("Press Ctrl+C to stop the simulation.\n");

    trafficLightController();
    printf("Traffic Light Controller has stopped.\n");
    
    return 0;
}