//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>

volatile sig_atomic_t run_monitor = 1;  // Flag for running the monitor

void handle_signal(int signal) {
    run_monitor = 0;  // Set flag to stop the monitor
}

void log_temperature(double temperature) {
    FILE *log_file = fopen("temperature_log.txt", "a");
    if (log_file == NULL) {
        perror("Failed to open log file");
        return;
    }
    time_t now = time(NULL);
    fprintf(log_file, "%s - Temperature: %.2f°C\n", ctime(&now), temperature);
    fclose(log_file);
}

double read_temperature() {
    // Simulate temperature reading
    return (rand() % 100) + (rand() % 100) / 100.0;  // Random temperature between 0 and 100
}

void display_temperature(double temperature) {
    printf("\rCurrent Temperature: %.2f°C", temperature);
    fflush(stdout);  // Ensure the output is printed immediately
}

int main() {
    srand(time(NULL));  // Seed random number generator
    signal(SIGINT, handle_signal);  // Handle interrupt signal

    printf("Temperature Monitor Starting...\n");
    printf("Press Ctrl+C to stop monitoring.\n");

    while (run_monitor) {
        double temperature = read_temperature();  // Read temperature
        display_temperature(temperature);         // Display temperature
        log_temperature(temperature);              // Log temperature
        
        sleep(2);  // Sleep for 2 seconds before the next reading
    }

    printf("\nStopping Temperature Monitor...\n");
    return 0;
}