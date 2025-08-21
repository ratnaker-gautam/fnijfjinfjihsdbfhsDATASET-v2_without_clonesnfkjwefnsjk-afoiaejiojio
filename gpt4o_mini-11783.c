//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_YEARS 5000
#define MAX_EVENTS 100
#define MAX_INPUT_LENGTH 100

typedef struct {
    int year;
    char description[100];
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int eventCount;
} Timeline;

Timeline timeline;

void initializeTimeline() {
    timeline.eventCount = 0;
}

void addEvent(int year, const char *description) {
    if (timeline.eventCount < MAX_EVENTS) {
        timeline.events[timeline.eventCount].year = year;
        strncpy(timeline.events[timeline.eventCount].description, description, sizeof(timeline.events[timeline.eventCount].description) - 1);
        timeline.eventCount++;
        printf("Added event: %s in year %d.\n", description, year);
    } else {
        printf("Event limit reached!\n");
    }
}

void displayTimeline() {
    printf("** Timeline of Events **\n");
    for (int i = 0; i < timeline.eventCount; i++) {
        printf("%d: %s\n", timeline.events[i].year, timeline.events[i].description);
    }
}

void travelToYear(int year) {
    if (year < 0 || year > MAX_YEARS) {
        printf("Invalid year. Please choose a year between 0 and %d.\n", MAX_YEARS);
        return;
    }

    printf("You have traveled to the year %d.\n", year);
    int foundEvent = 0;
    for (int i = 0; i < timeline.eventCount; i++) {
        if (timeline.events[i].year == year) {
            printf("Event: %s\n", timeline.events[i].description);
            foundEvent = 1;
        }
    }
    if (!foundEvent) {
        printf("No recorded events for this year.\n");
    }
}

void showMenu() {
    printf("\n** Time Travel Simulator **\n");
    printf("1. Add Event\n");
    printf("2. Display Timeline\n");
    printf("3. Travel to Year\n");
    printf("4. Exit\n");
    printf("Please choose an option (1-4): ");
}

int main() {
    initializeTimeline();
    int choice;
    
    addEvent(1776, "American Declaration of Independence");
    addEvent(1861, "Start of the American Civil War");
    addEvent(1969, "First Moon Landing");
    
    while (1) {
        showMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                int year;
                char description[MAX_INPUT_LENGTH];

                printf("Enter year: ");
                scanf("%d", &year);
                printf("Enter event description: ");
                while (getchar() != '\n'); // clear input buffer
                fgets(description, sizeof(description), stdin);
                description[strcspn(description, "\n")] = 0; // remove newline

                addEvent(year, description);
                break;
            }
            case 2:
                displayTimeline();
                break;
            case 3: {
                int year;
                printf("Enter year to travel to: ");
                scanf("%d", &year);
                travelToYear(year);
                break;
            }
            case 4:
                printf("Thank you for using the Time Travel Simulator. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}