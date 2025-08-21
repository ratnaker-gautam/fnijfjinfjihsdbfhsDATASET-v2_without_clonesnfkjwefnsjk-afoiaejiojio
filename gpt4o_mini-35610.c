//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMPERATURES 100
#define RECORDING_INTERVAL 60 // seconds
#define TEMPERATURE_MIN -30 // Minimum temperature for the sensor
#define TEMPERATURE_MAX 50 // Maximum temperature for the sensor

// Structure to hold temperature records
typedef struct {
    time_t timestamp;
    float value;
} TemperatureRecord;

// Function to simulate reading the temperature from a sensor
float readTemperature() {
    // Generate a random temperature within the defined limits
    return ((rand() % (TEMPERATURE_MAX * 100)) - (TEMPERATURE_MIN * 100)) / 100.0;
}

// Function to display the temperature records in a peaceful manner
void displayRecords(TemperatureRecord records[], int count) {
    printf("\n--- Temperature Records ---\n");
    printf("| %-15s | %-10s |\n", "Timestamp", "Temperature");
    printf("---------------------------------\n");

    for (int i = 0; i < count; i++) {
        char buffer[26];
        struct tm* tm_info;

        tm_info = localtime(&records[i].timestamp);
        strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
        
        printf("| %-15s | %-10.2f |\n", buffer, records[i].value);
    }

    printf("---------------------------------\n");
}

// Function to log the temperature
void logTemperature(TemperatureRecord records[], int* count) {
    if (*count < MAX_TEMPERATURES) {
        records[*count].timestamp = time(NULL);
        records[*count].value = readTemperature();
        (*count)++;
    } else {
        printf("Maximum record limit reached. Cannot log more temperatures.\n");
    }
}

// Main temperature monitoring program
int main() {
    TemperatureRecord records[MAX_TEMPERATURES];
    int recordCount = 0;

    srand(time(NULL)); // Seed the random number generator

    printf("Welcome to the Peaceful Temperature Monitor.\n");
    printf("Logging temperatures in a calm and serene manner...\n");

    time_t startTime = time(NULL);

    while (1) {
        time_t currentTime = time(NULL);

        // Log temperature at regular intervals
        if (difftime(currentTime, startTime) >= RECORDING_INTERVAL) {
            logTemperature(records, &recordCount);
            startTime = currentTime; // Reset start time for the next interval

            // Display records whenever a new temperature is logged
            displayRecords(records, recordCount);

            // Create a peaceful pause
            printf("\nTake a moment to appreciate the beauty of nature...\n");
            sleep(RECORDING_INTERVAL); // Simulating a pause in the loop
        }
    }
    
    return 0;
}