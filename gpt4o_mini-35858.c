//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_YEARS 10000
#define MAX_EVENTS 100

typedef struct {
    char description[256];
    int year;
} TimeEvent;

typedef struct {
    TimeEvent events[MAX_EVENTS];
    int count;
} TimeMachine;

// Function to initialize the time machine
void initialize(TimeMachine* tm) {
    tm->count = 0;
}

// Function to add an event to the time machine
void addEvent(TimeMachine* tm, const char* description, int year) {
    if (tm->count < MAX_EVENTS) {
        strcpy(tm->events[tm->count].description, description);
        tm->events[tm->count].year = year;
        tm->count++;
    } else {
        printf("Error: Cannot add more events, limit reached.\n");
    }
}

// Function to display a year and its events
void displayEvents(const TimeMachine* tm, int year) {
    printf("Events in the year %d:\n", year);
    int found = 0;
    for (int i = 0; i < tm->count; i++) {
        if (tm->events[i].year == year) {
            printf(" - %s\n", tm->events[i].description);
            found = 1;
        }
    }
    if (!found) {
        printf("No events found in this year.\n");
    }
}

// Function to travel to a specific year
void travelToYear(const TimeMachine* tm, int year) {
    printf("Traveling to the year %d...\n", year);
    displayEvents(tm, year);
}

void showMenu() {
    printf("Time Travel Simulator\n");
    printf("1. Add event\n");
    printf("2. Travel to year\n");
    printf("3. Show all events\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    TimeMachine timeMachine;
    initialize(&timeMachine);

    int option;
    char description[256];
    int year;

    while (1) {
        showMenu();
        scanf("%d", &option);

        switch (option) {
            case 1: // Add an event
                printf("Enter the event description: ");
                getchar();  // to consume the newline
                fgets(description, sizeof(description), stdin);
                description[strcspn(description, "\n")] = 0; // Remove trailing newline
                printf("Enter the year of the event: ");
                scanf("%d", &year);
                addEvent(&timeMachine, description, year);
                break;

            case 2: // Travel to a year
                printf("Enter the year to travel to: ");
                scanf("%d", &year);
                if (year < 0 || year >= MAX_YEARS) {
                    printf("Invalid year. Please choose a year between 0 and %d.\n", MAX_YEARS - 1);
                } else {
                    travelToYear(&timeMachine, year);
                }
                break;

            case 3: // Show all events
                for (int y = 0; y < MAX_YEARS; y++) {
                    displayEvents(&timeMachine, y);
                }
                break;

            case 4: // Exit
                printf("Exiting the Time Travel Simulator. Safe travels!\n");
                exit(0);

            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}