//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100

typedef struct {
    int year;
    int month;
    int day;
    char *description;
} Event;

Event events[MAX_EVENTS];
int num_events = 0;

void add_event(int year, int month, int day, char *description) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Too many events.\n");
        return;
    }

    events[num_events].year = year;
    events[num_events].month = month;
    events[num_events].day = day;
    events[num_events].description = description;
    num_events++;
}

void print_event(Event event) {
    printf("%d-%d-%d: %s\n", event.year, event.month, event.day, event.description);
}

void print_events() {
    for (int i = 0; i < num_events; i++) {
        print_event(events[i]);
    }
}

int main() {
    // Seed the random number generator with the current time.
    srand(time(NULL));

    // Add some random events to the list.
    add_event(1985, 3, 6, "I was born.");
    add_event(2001, 9, 11, "9/11 attacks.");
    add_event(2008, 11, 4, "Barack Obama elected president.");
    add_event(2016, 11, 8, "Donald Trump elected president.");
    add_event(2020, 1, 20, "Joe Biden inaugurated as president.");

    // Print the list of events.
    print_events();

    // Now, let's simulate a time travel journey.
    int current_year = 2023;
    int current_month = 1;
    int current_day = 1;

    while (1) {
        // Get a random year, month, and day.
        int year = rand() % 3000 + 1;
        int month = rand() % 12 + 1;
        int day = rand() % 31 + 1;

        // Check if the user wants to quit.
        if (year == 0 && month == 0 && day == 0) {
            break;
        }

        // Travel to the specified date.
        current_year = year;
        current_month = month;
        current_day = day;

        // Print the current date.
        printf("Current date: %d-%d-%d\n", current_year, current_month, current_day);

        // Check if there are any events on this date.
        for (int i = 0; i < num_events; i++) {
            if (events[i].year == current_year && events[i].month == current_month && events[i].day == current_day) {
                // Print the event.
                printf("Event: %s\n", events[i].description);
            }
        }
    }

    return 0;
}