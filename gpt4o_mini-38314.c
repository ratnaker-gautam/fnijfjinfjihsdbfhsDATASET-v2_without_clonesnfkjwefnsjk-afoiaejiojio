//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_DESCRIPTION 256

typedef struct {
    int year;
    char description[MAX_DESCRIPTION];
} TimeEvent;

typedef struct {
    TimeEvent events[MAX_EVENTS];
    int eventCount;
} TimeMachine;

void initializeTimeMachine(TimeMachine *tm) {
    tm->eventCount = 0;
}

void addEvent(TimeMachine *tm, int year, const char *description) {
    if (tm->eventCount < MAX_EVENTS) {
        tm->events[tm->eventCount].year = year;
        strncpy(tm->events[tm->eventCount].description, description, MAX_DESCRIPTION - 1);
        tm->events[tm->eventCount].description[MAX_DESCRIPTION - 1] = '\0'; // Ensure null-termination
        tm->eventCount++;
    } else {
        printf("Event history full! Cannot add more events.\n");
    }
}

void displayEvents(const TimeMachine *tm) {
    printf("Time Machine Event History:\n");
    for (int i = 0; i < tm->eventCount; i++) {
        printf("Year %d: %s\n", tm->events[i].year, tm->events[i].description);
    }
}

void travelToYear(const TimeMachine *tm) {
    int targetYear;
    printf("Enter the year you wish to travel to: ");
    scanf("%d", &targetYear);

    printf("You are traveling to the year %d...\n", targetYear);
    
    int found = 0;
    for (int i = 0; i < tm->eventCount; i++) {
        if (tm->events[i].year == targetYear) {
            printf("Event found: %s\n", tm->events[i].description);
            found = 1;
            break;
        }
    }
    
    if (!found) {
        printf("No events recorded for the year %d.\n", targetYear);
    }
}

void sherlockHolmesQuotation() {
    printf("Sherlock Holmes: \"When you have eliminated the impossible, whatever remains, however improbable, must be the truth.\"\n");
}

int main() {
    TimeMachine timeMachine;
    initializeTimeMachine(&timeMachine);

    addEvent(&timeMachine, 1887, "A Study in Scarlet published.");
    addEvent(&timeMachine, 1890, "The Sign of the Four published.");
    addEvent(&timeMachine, 1891, "The Adventures of Sherlock Holmes published.");
    addEvent(&timeMachine, 1893, "The Final Problem published.");
    
    int choice;
    do {
        printf("\n--- Sherlock Holmes Time Travel Simulator ---\n");
        printf("1. Display Events\n");
        printf("2. Travel to a Year\n");
        printf("3. Random Sherlock Holmes Quotation\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayEvents(&timeMachine);
                break;
            case 2:
                travelToYear(&timeMachine);
                break;
            case 3:
                sherlockHolmesQuotation();
                break;
            case 4:
                printf("Thank you for using the Sherlock Holmes Time Travel Simulator. Farewell!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}