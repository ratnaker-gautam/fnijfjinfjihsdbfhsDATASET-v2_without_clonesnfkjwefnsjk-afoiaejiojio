//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP_HISTORY 100

typedef struct {
    time_t timestamp;
    float temperature;
} TempHistory;

void addTempHistory(TempHistory *history, float temp) {
    if (history->timestamp == 0) {
        history->timestamp = time(NULL);
    }
    if (history->temperature!= temp) {
        history->temperature = temp;
        history->timestamp = time(NULL);
    }
}

void printTempHistory(TempHistory *history) {
    printf("Temperature History:\n");
    if (history->timestamp == 0) {
        printf("  No data yet.\n");
    } else {
        printf("  Last updated: %s\n", ctime(&history->timestamp));
        printf("  Current temperature: %.2f\n", history->temperature);
    }
}

int main() {
    TempHistory tempHistory = {0};
    float currentTemp = 0;
    int numReadings = 0;

    printf("Welcome to the Temperature Monitor!\n");
    printf("Reading temperature...\n");

    while (1) {
        currentTemp = rand() % 101; // Simulate random temperature readings
        addTempHistory(&tempHistory, currentTemp);
        numReadings++;

        if (numReadings > MAX_TEMP_HISTORY) {
            numReadings = MAX_TEMP_HISTORY;
        }

        printTempHistory(&tempHistory);
        printf("\n");

        sleep(1); // Wait for 1 second before taking another reading
    }

    return 0;
}