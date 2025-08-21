//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define THRESHOLD 75
#define MAX_HISTORY 10

typedef struct {
    int history[MAX_HISTORY];
    int index;
    int count;
} TempHistory;

void initialize_history(TempHistory* tempHistory) {
    for (int i = 0; i < MAX_HISTORY; i++) {
        tempHistory->history[i] = 0;
    }
    tempHistory->index = 0;
    tempHistory->count = 0;
}

void record_temperature(TempHistory* tempHistory, int temperature) {
    tempHistory->history[tempHistory->index] = temperature;
    tempHistory->index = (tempHistory->index + 1) % MAX_HISTORY;
    if (tempHistory->count < MAX_HISTORY) {
        tempHistory->count++;
    }
}

void display_history(const TempHistory* tempHistory) {
    printf("Recent temperatures recorded in the kingdom's great hall:\n");
    for (int i = 0; i < tempHistory->count; i++) {
        printf("Temperature %d: %d °F\n", i + 1, tempHistory->history[(tempHistory->index + i) % MAX_HISTORY]);
    }
}

void check_temperature(int temperature) {
    if (temperature > THRESHOLD) {
        printf("Alas! The temperature %d °F exceedeth the treacherous threshold of %d °F!\n", temperature, THRESHOLD);
    } else {
        printf("Huzzah! The temperature %d °F is within the safe limits.\n", temperature);
    }
}

int gather_temperature_reading() {
    // Simulate gathering of temperature reading
    return rand() % 100; // Simulates a temperature from 0-99 °F
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    TempHistory tempHistory;
    initialize_history(&tempHistory);
    
    printf("Welcome to the Royal Temperature Monitor of the Medieval Realm!\n");
    printf("- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - \n");
    
    for (int day = 1; day <= 30; day++) {
        printf("On day %d of the month, the wise sages shall gather a temperature reading:\n", day);
        int current_temp = gather_temperature_reading();
        printf("The current temperature in the castle's courtyard is: %d °F\n", current_temp);
        
        check_temperature(current_temp);
        record_temperature(&tempHistory, current_temp);
        
        printf("The temperature hath been recorded.\n");
        display_history(&tempHistory);
        
        printf("- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - \n");
        
        // A wait for the next day's reading, simulating time passage in the realm
        printf("The kingdom’s scholars take their leisure for a day...\n");
    }
    
    printf("And thus concludes the month of temperature measurement.\n");
    printf("May the seasons keep thy realm prosperous and warm!\n");

    return 0;
}