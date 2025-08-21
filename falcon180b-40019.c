//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 80

struct event {
    time_t time;
    char description[MAX_EVENT_LENGTH];
};

int main() {
    struct event events[MAX_EVENTS];
    int num_events = 0;

    srand(time(NULL));

    // Generate random events
    for (int i = 0; i < MAX_EVENTS; i++) {
        events[i].time = rand() % (24 * 60 * 60);
        sprintf(events[i].description, "Event %d at %ld", i + 1, events[i].time);
        num_events++;
    }

    // Sort events by time
    for (int i = 0; i < num_events - 1; i++) {
        for (int j = i + 1; j < num_events; j++) {
            if (events[i].time > events[j].time) {
                struct event temp = events[i];
                events[i] = events[j];
                events[j] = temp;
            }
        }
    }

    // Print sorted list of events
    printf("Sorted List of Events:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s\n", events[i].description);
    }

    // Ask user for target event
    printf("\nEnter the number of the event you wish to travel to: ");
    scanf("%d", &num_events);

    // Travel back in time
    time_t target_time = events[num_events - 1].time;
    time_t current_time = time(NULL);

    while (current_time > target_time) {
        sleep(1);
        current_time = time(NULL);
    }

    printf("\nYou have successfully traveled back in time to event %d.\n", num_events);

    return 0;
}