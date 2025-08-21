//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 100
#define EVENT_LENGTH 256

typedef struct {
    int year;
    char event[EVENT_LENGTH];
} TimeEvent;

TimeEvent timeline[MAX_EVENTS];
int eventCount = 0;

void initTimeline() {
    // Populate timeline with some historical events
    timeline[0].year = 1776;
    strcpy(timeline[0].event, "Declaration of Independence in the United States.");
    
    timeline[1].year = 1865;
    strcpy(timeline[1].event, "End of the American Civil War.");
    
    timeline[2].year = 1969;
    strcpy(timeline[2].event, "First Moon Landing by Apollo 11.");
    
    timeline[3].year = 1989;
    strcpy(timeline[3].event, "Fall of the Berlin Wall.");
    
    timeline[4].year = 2001;
    strcpy(timeline[4].event, "Introduction of Wikipedia.");
    
    eventCount = 5; // Total number of events in the timeline
}

void displayYearEvents(int year) {
    int found = 0;
    printf("Events in the year %d:\n", year);
    for (int i = 0; i < eventCount; i++) {
        if (timeline[i].year == year) {
            printf("  - %s\n", timeline[i].event);
            found = 1;
        }
    }
    if (!found) {
        printf("  No significant events found for the year %d.\n", year);
    }
}

void timeTravel() {
    int year;
    printf("Enter a year to time travel to (e.g., 1969): ");
    scanf("%d", &year);
    
    // Simulate the time travel
    printf("Traveling to the year %d...\n", year);
    
    // Display events for that year
    displayYearEvents(year);
}

int main() {
    printf("Welcome to the Time Travel Simulator!\n");
    initTimeline();
    
    char choice;
    
    do {
        timeTravel();
        printf("Do you want to travel again? (y/n): ");
        scanf(" %c", &choice);
    } while (choice == 'y' || choice == 'Y');
    
    printf("Thank you for using the Time Travel Simulator! Goodbye!\n");
    return 0;
}