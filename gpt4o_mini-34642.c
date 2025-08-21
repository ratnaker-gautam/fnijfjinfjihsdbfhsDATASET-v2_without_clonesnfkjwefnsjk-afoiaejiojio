//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_YEARS 5000
#define NUM_EVENTS 5

typedef struct {
    int year;
    char description[100];
} Event;

typedef struct {
    Event events[NUM_EVENTS];
    int eventCount;
} TimeMachine;

void initializeTimeMachine(TimeMachine *tm) {
    tm->eventCount = 0;
}

void addEvent(TimeMachine *tm, int year, const char *description) {
    if (tm->eventCount < NUM_EVENTS) {
        tm->events[tm->eventCount].year = year;
        strncpy(tm->events[tm->eventCount].description, description, sizeof(tm->events[tm->eventCount].description) - 1);
        tm->eventCount++;
    } else {
        printf("Event log is full!\n");
    }
}

void listEvents(const TimeMachine *tm) {
    printf("Events recorded in the Time Machine:\n");
    for (int i = 0; i < tm->eventCount; i++) {
        printf("%d: %s\n", tm->events[i].year, tm->events[i].description);
    }
}

void timeTravel(int targetYear) {
    time_t t;
    struct tm *tm_info;
    
    t = time(NULL);
    tm_info = localtime(&t);
    
    printf("Current Date: %s", asctime(tm_info));
    printf("Traveling to the year %d...\n", targetYear);
    // Simulating the time travel by changing the current time
    tm_info->tm_year = targetYear - 1900; // Year is counted from 1900
    mktime(tm_info); // Normalize the structure
    
    printf("Arrived in year %d: %s", targetYear, asctime(tm_info));
}

int main() {
    TimeMachine tm;
    initializeTimeMachine(&tm);
    
    int choice, year;
    char description[100];
    
    addEvent(&tm, 1776, "American Declaration of Independence");
    addEvent(&tm, 1865, "End of American Civil War");
    addEvent(&tm, 1969, "First Moon Landing");
    addEvent(&tm, 1989, "Fall of the Berlin Wall");
    addEvent(&tm, 2000, "Y2K Scare");
    
    while (1) {
        printf("\nTime Travel Simulator\n");
        printf("1. List Historical Events\n");
        printf("2. Time Travel to a Year\n");
        printf("3. Add a Historical Event\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                listEvents(&tm);
                break;
            case 2:
                printf("Enter the year to travel to: ");
                scanf("%d", &year);
                if (year < 1900 || year > 3000) {
                    printf("Year out of bounds! Please choose a year between 1900 and 3000.\n");
                } else {
                    timeTravel(year);
                }
                break;
            case 3:
                printf("Enter year of the event: ");
                scanf("%d", &year);
                printf("Enter description of the event: ");
                getchar(); // Clear buffer
                fgets(description, sizeof(description), stdin);
                description[strcspn(description, "\n")] = 0; // Remove newline character
                addEvent(&tm, year, description);
                break;
            case 4:
                printf("Exiting the Time Travel Simulator. Thanks for traveling with us!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}