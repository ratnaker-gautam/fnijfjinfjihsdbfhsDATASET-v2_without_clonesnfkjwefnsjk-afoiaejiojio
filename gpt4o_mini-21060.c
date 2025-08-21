//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

volatile sig_atomic_t keep_running = 1;

void handle_signal(int signal) {
    keep_running = 0;
}

void print_usage() {
    printf("Usage: ./temp_monitor [threshold]\n");
    printf("Monitor temperature and alert if it exceeds the threshold.\n");
}

float get_temperature() {
    // Simulate reading temperature from a sensor
    return (rand() % 100) + ((float)(rand() % 100) / 100);
}

void monitor_temperature(float threshold) {
    srand(time(NULL));
    
    while (keep_running) {
        float current_temp = get_temperature();
        printf("Current Temperature: %.2f°C\n", current_temp);
        
        if (current_temp > threshold) {
            printf("Alert! Temperature has exceeded the threshold of %.2f°C!\n", threshold);
        }

        usleep(1000000); // Sleep for 1 second
    }
    
    printf("Temperature monitoring stopped.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage();
        return EXIT_FAILURE;
    }

    float threshold = atof(argv[1]);
    if (threshold <= 0) {
        printf("Please provide a valid temperature threshold.\n");
        return EXIT_FAILURE;
    }

    signal(SIGINT, handle_signal); // Handle Ctrl+C gracefully

    printf("Starting temperature monitor with a threshold of %.2f°C...\n", threshold);
    
    monitor_temperature(threshold);

    return EXIT_SUCCESS;
}