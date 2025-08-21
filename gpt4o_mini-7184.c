//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_YEAR 3000

typedef struct {
    int year;
    char event[256];
} TimeEvent;

TimeEvent timeline[MAX_EVENTS];
int eventCount = 0;

void addEvent(int year, const char *event) {
    if (eventCount < MAX_EVENTS) {
        timeline[eventCount].year = year;
        strncpy(timeline[eventCount].event, event, 255);
        timeline[eventCount].event[255] = '\0'; // Ensure null-termination
        eventCount++;
    } else {
        printf("Event list is full!\n");
    }
}

void displayEvents(int year) {
    int found = 0;
    printf("Events in the year %d:\n", year);
    for (int i = 0; i < eventCount; i++) {
        if (timeline[i].year == year) {
            printf(" - %s\n", timeline[i].event);
            found = 1;
        }
    }
    if (!found) {
        printf("No events found in %d.\n", year);
    }
}

void displayMenu() {
    printf("\n*** Time Travel Simulator ***\n");
    printf("1. Travel to a Year\n");
    printf("2. Add an Event\n");
    printf("3. Display All Events\n");
    printf("4. Exit\n");
}

int main() {
    int choice, year;
    char event[256];

    // Sample events for testing
    addEvent(1969, "First human Moon landing.");
    addEvent(1989, "Fall of the Berlin Wall.");
    addEvent(2000, "Y2K scare.");
    addEvent(2020, "Global pandemic of COVID-19.");

    while (1) {
        displayMenu();
        printf("Please select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the year you want to travel to: ");
                scanf("%d", &year);
                if (year <= MAX_YEAR) {
                    displayEvents(year);
                    printf("You have traveled to the year %d!\n", year);
                } else {
                    printf("Year out of bounds! Please enter a year up to %d.\n", MAX_YEAR);
                }
                break;
            case 2:
                printf("Enter the year for the event: ");
                scanf("%d", &year);
                printf("Enter the event description: ");
                getchar(); // Clear newline character from input buffer
                fgets(event, sizeof(event), stdin);
                event[strcspn(event, "\n")] = 0; // Remove newline character
                addEvent(year, event);
                printf("Event added successfully!\n");
                break;
            case 3:
                printf("Displaying all events:\n");
                for (int i = 0; i < eventCount; i++) {
                    printf("Year %d: %s\n", timeline[i].year, timeline[i].event);
                }
                break;
            case 4:
                printf("Exiting the Time Travel Simulator. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}