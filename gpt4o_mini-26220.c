//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define TEMPERATURE_THRESHOLD 30.0  // Threshold temperature for warning

// Function declarations
void display_header();
float read_temperature();
void log_temperature(float temperature);
void display_warning(float temperature);
void display_goodbye();

int main() {
    // Welcome to the temperature monitoring program
    display_header();

    while (1) {
        float current_temperature = read_temperature();
        log_temperature(current_temperature);

        // Check if temperature exceeds the threshold
        if (current_temperature > TEMPERATURE_THRESHOLD) {
            display_warning(current_temperature);
        } else {
            printf("Current Temperature: %.2f °C - All systems normal.\n\n", current_temperature);
        }

        // Sleep for 5 seconds before the next reading
        sleep(5);
    }

    display_goodbye();
    return 0;
}

// Function to display the header for the program
void display_header() {
    printf("***********************************************\n");
    printf("*            Temperature Monitor              *\n");
    printf("*                                             *\n");
    printf("*        Monitoring Nature's Temperature      *\n");
    printf("***********************************************\n\n");
}

// Function to simulate reading the temperature
float read_temperature() {
    // Using a random number generator for temperature simulation
    srand(time(NULL));
    float temperature = (float)(rand() % 100);  // Random temperature between 0 and 99
    return temperature;
}

// Function to log the current temperature to a file
void log_temperature(float temperature) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file == NULL) {
        perror("Failed to open log file");
        return;
    }
    fprintf(file, "Logged Temperature: %.2f °C at %s", temperature, ctime(&(time_t){time(NULL)}));
    fclose(file);
}

// Function to display a warning message if temperature exceeds threshold
void display_warning(float temperature) {
    printf("🚨 WARNING! 🚨\n");
    printf("Current Temperature: %.2f °C - Exceeds threshold of %.2f °C!\n", temperature, TEMPERATURE_THRESHOLD);
    printf("Immediate action may be required to avoid overheating!\n\n");
}

// Function to display goodbye message (not reachable in this version, just for completion)
void display_goodbye() {
    printf("Thank you for using the Temperature Monitor.\n");
    printf("Stay safe and cool!\n");
}