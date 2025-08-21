//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_DESC_LENGTH 256

typedef struct {
    int year;
    int month;
    int day;
    char description[EVENT_DESC_LENGTH];
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int count;
} EventList;

// Function prototypes
void initializeEvents(EventList *eventList);
void addEvent(EventList *eventList, int year, int month, int day, const char *description);
void displayEvents(const EventList *eventList);
void timeTravel(const EventList *eventList);
int isValidDate(int year, int month, int day);

int main() {
    EventList eventList;
    initializeEvents(&eventList);

    printf("Welcome to the Time Travel Simulator!\n");
    printf("You can travel to historical events or your own custom dates.\n\n");

    addEvent(&eventList, 1776, 7, 4, "American Declaration of Independence");
    addEvent(&eventList, 1969, 7, 20, "First Moon Landing");
    addEvent(&eventList, 1989, 11, 9, "Fall of the Berlin Wall");
    addEvent(&eventList, 2000, 1, 1, "Y2K Bug Fizzle");
    
    int choice;
    while (1) {
        printf("1. Display Historical Events\n");
        printf("2. Time Travel to a Selected Event\n");
        printf("3. Add a Custom Event\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayEvents(&eventList);
                break;
            case 2:
                timeTravel(&eventList);
                break;
            case 3: {
                int year, month, day;
                char description[EVENT_DESC_LENGTH];
                printf("Enter year (YYYY): ");
                scanf("%d", &year);
                printf("Enter month (MM): ");
                scanf("%d", &month);
                printf("Enter day (DD): ");
                scanf("%d", &day);
                printf("Enter event description: ");
                getchar(); // to consume newline
                fgets(description, EVENT_DESC_LENGTH, stdin);
                description[strcspn(description, "\n")] = 0; // Remove newline character

                if (isValidDate(year, month, day)) {
                    addEvent(&eventList, year, month, day, description);
                } else {
                    printf("Invalid date. Please try again.\n");
                }
                break;
            }
            case 4:
                printf("Exiting Time Travel Simulator. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
        printf("\n");
    }
    return 0;
}

void initializeEvents(EventList *eventList) {
    eventList->count = 0;
}

void addEvent(EventList *eventList, int year, int month, int day, const char *description) {
    if (eventList->count < MAX_EVENTS) {
        eventList->events[eventList->count].year = year;
        eventList->events[eventList->count].month = month;
        eventList->events[eventList->count].day = day;
        strncpy(eventList->events[eventList->count].description, description, EVENT_DESC_LENGTH - 1);
        eventList->events[eventList->count].description[EVENT_DESC_LENGTH - 1] = '\0'; // Ensure null-termination
        eventList->count++;
        printf("Event added successfully!\n");
    } else {
        printf("Event list is full. Cannot add more events.\n");
    }
}

void displayEvents(const EventList *eventList) {
    if (eventList->count == 0) {
        printf("No historical events to display.\n");
        return;
    }

    printf("Historical Events:\n");
    for (int i = 0; i < eventList->count; i++) {
        printf("%d. %04d-%02d-%02d: %s\n", i + 1,
               eventList->events[i].year,
               eventList->events[i].month,
               eventList->events[i].day,
               eventList->events[i].description);
    }
}

void timeTravel(const EventList *eventList) {
    int eventNumber;
    printf("Enter the event number you want to travel to: ");
    scanf("%d", &eventNumber);

    if (eventNumber < 1 || eventNumber > eventList->count) {
        printf("Invalid event number. Please try again.\n");
        return;
    }

    const Event *event = &eventList->events[eventNumber - 1];
    printf("Time Traveling to: %04d-%02d-%02d\n", event->year, event->month, event->day);
    printf("Event: %s\n", event->description);
    printf("You have traveled to the past! Enjoy your stay!\n");
}

int isValidDate(int year, int month, int day) {
    if (month < 1 || month > 12) return 0;
    if (day < 1 || day > 31) return 0;

    // Check for months with maximum days
    if (month == 2) {
        // Leap year check
        return (day <= (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0) ? 29 : 28));
    }
    if (month == 4 || month == 6 || month == 9 || month == 11) {
        return (day <= 30);
    }
    return 1; // January, March, May, July, August, October, December are all valid
}