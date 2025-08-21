//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

// Function prototypes
int read_temperature(void);
void print_temperature(float temperature);
void log_temperature(float temperature);

int main() {
    float temperature;
    FILE *log_file;

    // Open log file for writing
    log_file = fopen("temperature.log", "a");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    // Loop indefinitely
    while (1) {
        // Read temperature
        temperature = read_temperature();

        // Print temperature
        print_temperature(temperature);

        // Log temperature
        fprintf(log_file, "%f\n", temperature);
        fflush(log_file);

        // Wait for 1 second
        sleep(1);
    }

    return 0;
}

// Function to read temperature from sensor
int read_temperature() {
    // TODO: Implement temperature sensor reading code here
    return 0;
}

// Function to print temperature
void print_temperature(float temperature) {
    printf("Current temperature: %.2f C\n", temperature);
}

// Function to log temperature to file
void log_temperature(float temperature) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    fprintf(stdout, "%.2f C - %s", temperature, asctime(t));
}