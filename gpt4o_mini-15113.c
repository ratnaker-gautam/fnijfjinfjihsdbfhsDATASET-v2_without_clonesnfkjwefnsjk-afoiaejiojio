//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_ENTRIES 100

typedef struct {
    float temperature; // in Celsius
    char timestamp[30]; // to store the time of the reading
} TemperatureEntry;

void logTemperature(TemperatureEntry *entries, int *count) {
    if (*count >= MAX_ENTRIES) {
        printf("Maximum temperature entries reached. Cannot log more temperatures.\n");
        return;
    }

    // Simulating temperature reading for the demo
    entries[*count].temperature = (rand() % 3500) / 100.0; // Random temperature between 0.0 - 35.0
    snprintf(entries[*count].timestamp, sizeof(entries[*count].timestamp), "%s", __TIMESTAMP__);

    printf("Logged Temperature: %.2f °C at %s\n", entries[*count].temperature, entries[*count].timestamp);

    (*count)++;
}

void displayLog(TemperatureEntry *entries, int count) {
    printf("\n--- Temperature Log ---\n");
    for (int i = 0; i < count; i++) {
        printf("Entry %d: %.2f °C at %s\n", i + 1, entries[i].temperature, entries[i].timestamp);
    }
    printf("-----------------------\n");
}

void monitorTemperature(TemperatureEntry *entries, int *count) {
    while (1) {
        logTemperature(entries, count);
        sleep(5); // Log every 5 seconds
    }
}

int main() {
    TemperatureEntry tempEntries[MAX_ENTRIES];
    int entryCount = 0;

    printf("Welcome to the Peaceful Temperature Monitor\n");
    printf("Tracking the serenity of the climate.\n");

    // Start monitoring temperature
    monitorTemperature(tempEntries, &entryCount);
    
    return 0; // This point will never be reached due to the infinite loop
}