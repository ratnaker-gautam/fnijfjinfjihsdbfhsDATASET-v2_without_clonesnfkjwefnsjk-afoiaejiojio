//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_TIME_PERIODS 5
#define MAX_EVENTS 10

typedef struct {
    char name[50];
    char description[256];
    int year;
} Event;

typedef struct {
    int year;
    Event events[MAX_EVENTS];
    int event_count;
} TimePeriod;

TimePeriod timePeriods[MAX_TIME_PERIODS];
int timePeriodCount = 0;

void initTimePeriods() {
    // Initializing historical time periods with notable events
    TimePeriod tp;

    // 18th century
    tp.year = 1700;
    strcpy(tp.events[0].name, "The Age of Enlightenment");
    strcpy(tp.events[0].description, "A movement emphasizing reason and individualism.");
    tp.events[0].year = 1750;
    tp.event_count = 1;
    timePeriods[timePeriodCount++] = tp;

    // 19th century
    tp.year = 1800;
    strcpy(tp.events[0].name, "Industrial Revolution");
    strcpy(tp.events[0].description, "A period of technological advancement and industrial growth.");
    tp.events[0].year = 1760;
    tp.event_count = 1;
    timePeriods[timePeriodCount++] = tp;

    // 20th century
    tp.year = 1900;
    strcpy(tp.events[0].name, "World War I");
    strcpy(tp.events[0].description, "A global war originating in Europe.");
    tp.events[0].year = 1914;
    tp.event_count = 1;
    timePeriods[timePeriodCount++] = tp;

    // 21st century
    tp.year = 2000;
    strcpy(tp.events[0].name, "Rise of the Internet");
    strcpy(tp.events[0].description, "The explosion of internet technology and social media.");
    tp.events[0].year = 2004;
    tp.event_count = 1;
    timePeriods[timePeriodCount++] = tp;
}

void displayTimePeriods() {
    printf("Available Time Periods:\n");
    for (int i = 0; i < timePeriodCount; i++) {
        printf("%d: Year %d\n", i + 1, timePeriods[i].year);
    }
}

void displayEvents(int tpIndex) {
    printf("Events in %d:\n", timePeriods[tpIndex].year);
    for (int j = 0; j < timePeriods[tpIndex].event_count; j++) {
        printf("  %s (%d): %s\n", timePeriods[tpIndex].events[j].name, timePeriods[tpIndex].events[j].year, timePeriods[tpIndex].events[j].description);
    }
}

void timeTravel(int tpIndex) {
    printf("Traveling to the year %d...\n", timePeriods[tpIndex].year);
    displayEvents(tpIndex);
}

int main() {
    int choice;

    initTimePeriods();

    printf("Welcome to the Time Travel Simulator\n");
    do {
        displayTimePeriods();
        printf("Choose a time period to travel to (1-%d, 0 to exit): ", timePeriodCount);
        scanf("%d", &choice);

        if (choice > 0 && choice <= timePeriodCount) {
            timeTravel(choice - 1);
        } else if (choice != 0) {
            printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 0);

    printf("Thank you for using the Time Travel Simulator. Until next time!\n");
    return 0;
}