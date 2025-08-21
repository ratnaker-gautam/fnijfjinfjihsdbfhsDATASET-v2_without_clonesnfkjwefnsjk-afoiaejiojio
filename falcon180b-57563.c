//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100

typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
    char description[100];
} Event;

int main() {
    srand(time(NULL));
    Event events[MAX_EVENTS];
    int num_events = 0;

    // Add some example events
    events[num_events++] = (Event) {
       .year = 2022,
       .month = 10,
       .day = 21,
       .hour = 16,
       .minute = 29,
       .second = 0,
       .description = "Back to the Future Day"
    };

    events[num_events++] = (Event) {
       .year = 1963,
       .month = 11,
       .day = 22,
       .hour = 12,
       .minute = 30,
       .second = 6,
       .description = "JFK Assassination"
    };

    events[num_events++] = (Event) {
       .year = 1969,
       .month = 7,
       .day = 20,
       .hour = 20,
       .minute = 17,
       .second = 40,
       .description = "Apollo 11 Moon Landing"
    };

    // Shuffle the events
    for (int i = 0; i < num_events; i++) {
        int j = rand() % num_events;
        Event temp = events[i];
        events[i] = events[j];
        events[j] = temp;
    }

    // Print the events in chronological order
    for (int i = 0; i < num_events; i++) {
        printf("%s - %04d-%02d-%02d %02d:%02d:%02d\n", events[i].description, events[i].year, events[i].month, events[i].day, events[i].hour, events[i].minute, events[i].second);
    }

    return 0;
}