//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_ENTRIES 50

typedef struct {
    time_t timestamp;
    float temperature;
} TemperatureEntry;

void logTemperature(TemperatureEntry *entries, int *count, float temp) {
    if (*count < MAX_ENTRIES) {
        entries[*count].timestamp = time(NULL);
        entries[*count].temperature = temp;
        (*count)++;
    } else {
        // Shift entries to make space for new entry
        for (int i = 1; i < MAX_ENTRIES; i++) {
            entries[i - 1] = entries[i];
        }
        entries[MAX_ENTRIES - 1].timestamp = time(NULL);
        entries[MAX_ENTRIES - 1].temperature = temp;
    }
}

void displayGraph(TemperatureEntry *entries, int count) {
    printf("\nTemperature Graph:\n");

    for (int i = 0; i < count; i++) {
        int barLength = (int)(entries[i].temperature); // Scale temperature to bar length
        if (barLength < 0) barLength = 0; // Ensure non-negative length
        printf("%s%s: %.1f\n", (i == count - 1) ? "Most recent -> " : "", 
                             (i == 0 ? "*" : "|"), 
                             entries[i].temperature);

        for (int j = 0; j < barLength; j++) {
            printf("*");
        }
        printf("\n");
    }
}

float getRandomTemperature() {
    float minTemp = -10.0;
    float maxTemp = 40.0;
    return minTemp + (float)(rand()) / ((float)(RAND_MAX / (maxTemp - minTemp)));
}

int main() {
    TemperatureEntry entries[MAX_ENTRIES];
    int count = 0;
    srand(time(NULL));

    while (1) {
        float currentTemp = getRandomTemperature();
        logTemperature(entries, &count, currentTemp);
        
        displayGraph(entries, count);
        
        sleep(2); // Wait for 2 seconds before the next reading
    }

    return 0;
}