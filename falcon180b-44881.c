//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

// Function prototypes
void get_temperature(double *temperature);
void display_temperature(double temperature);
void log_temperature(double temperature);

int main() {
    double temperature;
    char choice;
    do {
        printf("Enter 't' to get temperature, 'd' to display logged temperatures, 'q' to quit: ");
        scanf("%c", &choice);
        switch (choice) {
            case 't':
                get_temperature(&temperature);
                display_temperature(temperature);
                log_temperature(temperature);
                break;
            case 'd':
                display_logged_temperatures();
                break;
            case 'q':
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 'q');
    return 0;
}

// Function to get temperature from sensor
void get_temperature(double *temperature) {
    // Code to get temperature from sensor and store in *temperature
}

// Function to display temperature
void display_temperature(double temperature) {
    printf("Current temperature: %.2f\n", temperature);
}

// Function to log temperature
void log_temperature(double temperature) {
    time_t now = time(NULL);
    char timestamp[20];
    strftime(timestamp, 20, "%Y-%m-%d %H:%M:%S", localtime(&now));
    FILE *log_file = fopen("temperature_log.txt", "a");
    if (log_file!= NULL) {
        fprintf(log_file, "%s: %.2f\n", timestamp, temperature);
        fclose(log_file);
    } else {
        printf("Error: Could not open log file.\n");
    }
}

// Function to display logged temperatures
void display_logged_temperatures() {
    FILE *log_file = fopen("temperature_log.txt", "r");
    if (log_file!= NULL) {
        char line[100];
        while (fgets(line, 100, log_file)!= NULL) {
            printf("%s", line);
        }
        fclose(log_file);
    } else {
        printf("No logged temperatures found.\n");
    }
}