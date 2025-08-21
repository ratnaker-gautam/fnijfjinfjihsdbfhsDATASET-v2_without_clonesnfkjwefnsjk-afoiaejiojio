//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100

typedef struct event {
    int year;
    int month;
    int day;
    char *description;
} event_t;

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of events
    event_t events[MAX_EVENTS];

    // Initialize the events
    for (int i = 0; i < MAX_EVENTS; i++) {
        events[i].year = rand() % 2023 + 1;
        events[i].month = rand() % 12 + 1;
        events[i].day = rand() % 28 + 1;
        events[i].description = malloc(100);
        sprintf(events[i].description, "Event %d", i);
    }

    // Get the user's input
    int year;
    int month;
    int day;
    printf("Enter a year: ");
    scanf("%d", &year);
    printf("Enter a month: ");
    scanf("%d", &month);
    printf("Enter a day: ");
    scanf("%d", &day);

    // Find the events that occurred on the user's input date
    int num_events = 0;
    for (int i = 0; i < MAX_EVENTS; i++) {
        if (events[i].year == year && events[i].month == month && events[i].day == day) {
            num_events++;
        }
    }

    // Print the events
    if (num_events == 0) {
        printf("No events occurred on that day.");
    } else {
        printf("The following events occurred on that day:\n");
        for (int i = 0; i < MAX_EVENTS; i++) {
            if (events[i].year == year && events[i].month == month && events[i].day == day) {
                printf("- %s\n", events[i].description);
            }
        }
    }

    // Free the memory allocated for the events
    for (int i = 0; i < MAX_EVENTS; i++) {
        free(events[i].description);
    }

    return 0;
}