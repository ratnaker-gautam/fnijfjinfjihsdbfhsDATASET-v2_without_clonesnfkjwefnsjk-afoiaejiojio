//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

// Function to simulate getting the current temperature.
// In a real-world application, this would read from a sensor.
float read_temperature() {
    // Simulating temperature readings by generating random float values.
    return (float)(rand() % 3000) / 10.0; // Random temperature between 0.0 and 300.0
}

// Function to log the current temperature into a file
void log_temperature(float temperature) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file == NULL) {
        fprintf(stderr, "Error opening log file!\n");
        return;
    }
    time_t current_time = time(NULL);
    fprintf(file, "%s - Temperature: %.2f °C\n", ctime(&current_time), temperature);
    fclose(file);
}

// Function to display a peaceful welcome message 
void display_welcome_message() {
    printf("============================================\n");
    printf("     Welcome to the Temperature Monitor     \n");
    printf("     Brought to you with peace in mind      \n");
    printf("               by Your Peaceful Dev         \n");
    printf("============================================\n\n");
}

// Function to perform the temperature monitoring
void monitor_temperature(int duration, int interval) {
    printf("Monitoring temperature for %d seconds with an interval of %d seconds...\n", duration, interval);
    for (int elapsed = 0; elapsed < duration; elapsed += interval) {
        float current_temp = read_temperature();
        printf("Current Temperature: %.2f °C\n", current_temp);
        log_temperature(current_temp);
        sleep(interval); // Pause for the specified interval
    }
    printf("Temperature monitoring completed. Logs have been saved.\n");
}

int main() {
    srand(time(NULL)); // Initialize random seed

    display_welcome_message();

    int duration = 30; // Duration for monitoring in seconds
    int interval = 5;  // Interval for readings in seconds

    monitor_temperature(duration, interval);
    
    printf("Thank you for using the Temperature Monitor. Stay peaceful!\n");

    return 0;
}