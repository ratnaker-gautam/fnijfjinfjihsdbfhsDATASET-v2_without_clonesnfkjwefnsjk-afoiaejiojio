//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TRAVEL 100
#define YEAR_START 1920
#define YEAR_END 2023

typedef struct {
    int year;
    char event[256];
} TimeEvent;

typedef struct {
    TimeEvent history[MAX_TRAVEL];
    int count;
} TimeMachine;

void initializeTimeMachine(TimeMachine* tm) {
    tm->count = 0;
}

void addEvent(TimeMachine* tm, int year, const char* event) {
    if (tm->count < MAX_TRAVEL) {
        tm->history[tm->count].year = year;
        strncpy(tm->history[tm->count].event, event, sizeof(tm->history[tm->count].event) - 1);
        tm->history[tm->count].event[sizeof(tm->history[tm->count].event) - 1] = '\0';
        tm->count++;
    } else {
        printf("Time Machine can't hold any more events!\n");
    }
}

void displayEvents(const TimeMachine* tm) {
    printf("\nTime Machine Events:\n");
    for (int i = 0; i < tm->count; i++) {
        printf("Year: %d - Event: %s\n", tm->history[i].year, tm->history[i].event);
    }
}

int isYearInRange(int year) {
    return year >= YEAR_START && year <= YEAR_END;
}

void travelToYear(const TimeMachine* tm, int year) {
    if (isYearInRange(year)) {
        printf("\nTraveling to the year %d...\n", year);
        
        int found = 0;
        for (int i = 0; i < tm->count; i++) {
            if (tm->history[i].year == year) {
                printf("You have arrived at a significant event: %s\n", tm->history[i].event);
                found = 1;
            }
        }
        
        if (!found) {
            printf("No significant events recorded for this year.\n");
        }
        
    } else {
        printf("The year %d is out of range for traveling.\n", year);
    }
}

int main() {
    TimeMachine timeMachine;
    initializeTimeMachine(&timeMachine);
    
    // Adding historical events
    addEvent(&timeMachine, 1969, "First moon landing.");
    addEvent(&timeMachine, 1989, "Fall of the Berlin Wall.");
    addEvent(&timeMachine, 2000, "Y2K scare.");
    addEvent(&timeMachine, 2001, "9/11 terrorist attacks.");
    addEvent(&timeMachine, 2020, "Global pandemic declaration.");
    addEvent(&timeMachine, 2022, "Mars Sample Return Mission announced.");
    
    // Main loop for traveling
    int year;
    char input[10];

    while (1) {
        displayEvents(&timeMachine);
        
        printf("\nEnter a year to travel to (or 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        
        if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting the Time Travel Simulator. Safe travels!\n");
            break;
        }
        
        year = atoi(input);
        travelToYear(&timeMachine, year);
    }

    return 0;
}