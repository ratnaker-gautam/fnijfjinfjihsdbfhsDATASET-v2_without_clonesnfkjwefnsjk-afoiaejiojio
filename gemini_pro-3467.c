//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int year;
    int month;
    int day;
} Date;

typedef struct {
    Date date;
    char *description;
} Event;

Event events[] = {
    { { 1969, 7, 20 }, "Apollo 11 lands on the Moon" },
    { { 1989, 11, 9 }, "Berlin Wall falls" },
    { { 1991, 8, 19 }, "Soviet Union collapses" },
    { { 2001, 9, 11 }, "9/11 terrorist attacks" },
    { { 2008, 8, 8 }, "Beijing Olympics begin" },
    { { 2012, 7, 27 }, "London Olympics begin" },
    { { 2016, 8, 5 }, "Rio Olympics begin" },
    { { 2020, 7, 23 }, "Tokyo Olympics begin" },
    { { 2024, 7, 26 }, "Paris Olympics begin" },
    { { 2028, 7, 21 }, "Los Angeles Olympics begin" }
};

int num_events = sizeof(events) / sizeof(Event);

void print_event(Event event) {
    printf("%d-%02d-%02d: %s\n", event.date.year, event.date.month, event.date.day, event.description);
}

int main() {
    srand(time(NULL));

    // Get a random date
    Date date;
    date.year = rand() % 2023;
    date.month = rand() % 12 + 1;
    date.day = rand() % 31 + 1;

    // Find the closest event to the random date
    int closest_event_index = -1;
    int closest_event_distance = 365 * 1000;  // 1000 years
    for (int i = 0; i < num_events; i++) {
        Event event = events[i];
        int distance = abs(date.year - event.date.year) * 365 + abs(date.month - event.date.month) * 30 + abs(date.day - event.date.day);
        if (distance < closest_event_distance) {
            closest_event_index = i;
            closest_event_distance = distance;
        }
    }

    // Print the closest event
    if (closest_event_index != -1) {
        Event closest_event = events[closest_event_index];
        printf("The closest event to %d-%02d-%02d is:\n", date.year, date.month, date.day);
        print_event(closest_event);
    } else {
        printf("No events found for the given date.\n");
    }

    return 0;
}