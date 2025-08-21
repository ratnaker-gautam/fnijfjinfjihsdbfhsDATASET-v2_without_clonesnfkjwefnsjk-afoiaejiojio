//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define LOG_FILE "temperature_log.txt"
#define MAX_READINGS 100
#define INTERVAL 2 // seconds
#define TEMP_THRESHOLD 75.0

typedef struct {
    time_t timestamp;
    float temperature;
} TemperatureReading;

void log_temperature(TemperatureReading readings[], int *index) {
    time(&readings[*index].timestamp);
    readings[*index].temperature = (float)(rand() % 100); // Simulate temperature between 0-99
    (*index)++;

    FILE *file = fopen(LOG_FILE, "a");
    if (file != NULL) {
        fprintf(file, "Timestamp: %sTemperature: %.2f°C\n", ctime(&readings[*index - 1].timestamp), readings[*index - 1].temperature);
        fclose(file);
        printf("Temperature logged: %.2f°C\n", readings[*index - 1].temperature);
    } else {
        perror("Error opening log file");
    }
}

void display_log() {
    char buffer[255];
    FILE *file = fopen(LOG_FILE, "r");
    if (file != NULL) {
        printf("\n--- Temperature Log ---\n");
        while (fgets(buffer, sizeof(buffer), file) != NULL) {
            printf("%s", buffer);
        }
        fclose(file);
    } else {
        perror("Error opening log file");
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    TemperatureReading readings[MAX_READINGS];
    int index = 0;
    char choice;

    while (index < MAX_READINGS) {
        log_temperature(readings, &index);
        sleep(INTERVAL);

        printf("\nOptions:\n");
        printf("1. View temperature log\n");
        printf("2. Continue logging\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        choice = getchar();
        getchar(); // consume newline

        switch (choice) {
            case '1':
                display_log();
                break;
            case '2':
                printf("Continuing to log temperatures...\n");
                break;
            case '3':
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid option, please try again.\n");
        }

        // Check if temperature exceeds threshold
        if (readings[index - 1].temperature > TEMP_THRESHOLD) {
            printf("Warning: Temperature exceeded threshold! Current: %.2f°C\n", readings[index - 1].temperature);
        }
    }

    printf("Maximum logging reach of %d readings. Exiting...\n", MAX_READINGS);
    return 0;
}