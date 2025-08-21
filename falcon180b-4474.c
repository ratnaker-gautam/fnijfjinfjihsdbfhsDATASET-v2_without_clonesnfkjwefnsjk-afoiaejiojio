//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_TEMP_DATA 1000
#define TEMP_DATA_INTERVAL 5 // seconds

// Struct to hold temperature data
typedef struct {
    time_t timestamp;
    float temperature;
} TempData;

TempData tempData[MAX_TEMP_DATA]; // Array to hold temperature data
int tempDataIndex = 0; // Index to keep track of temperature data

// Function to get current temperature
float getTemperature() {
    return rand() % 101; // Simulate random temperature between 0 and 100 degrees Celsius
}

// Function to display temperature data
void displayTempData() {
    printf("Temperature Data:\n");
    for (int i = 0; i < tempDataIndex; i++) {
        printf("%.2f degrees Celsius at %s\n", tempData[i].temperature, ctime(&tempData[i].timestamp));
    }
}

// Function to save temperature data to a file
void saveTempDataToFile() {
    FILE *file = fopen("temperature_data.txt", "w");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    for (int i = 0; i < tempDataIndex; i++) {
        fprintf(file, "%.2f, %s\n", tempData[i].temperature, ctime(&tempData[i].timestamp));
    }

    fclose(file);
    printf("Temperature data saved to file.\n");
}

int main() {
    srand(time(NULL));

    while (true) {
        float temperature = getTemperature();
        printf("Current temperature: %.2f degrees Celsius\n", temperature);

        if (tempDataIndex >= MAX_TEMP_DATA) {
            tempDataIndex = 0; // Wrap around if array is full
        }

        tempData[tempDataIndex].temperature = temperature;
        tempData[tempDataIndex].timestamp = time(NULL);
        tempDataIndex++;

        if (tempDataIndex >= MAX_TEMP_DATA) {
            saveTempDataToFile(); // Save data to file if array is full
        }

        sleep(TEMP_DATA_INTERVAL);
    }

    return 0;
}