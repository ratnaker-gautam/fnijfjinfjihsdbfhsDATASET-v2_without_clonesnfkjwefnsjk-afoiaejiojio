//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 50

typedef struct {
    char description[MAX_EVENT_LENGTH];
    time_t time;
} event_t;

event_t events[MAX_EVENTS];
int num_events = 0;

void add_event(const char* description, time_t time) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        return;
    }
    strncpy(events[num_events].description, description, MAX_EVENT_LENGTH);
    events[num_events].time = time;
    num_events++;
}

void time_travel(time_t target_time) {
    if (num_events == 0) {
        printf("Error: No events to time travel to.\n");
        return;
    }
    time_t current_time = time(NULL);
    for (int i = 0; i < num_events; i++) {
        if (events[i].time == target_time) {
            printf("You have arrived at the event:\n%s\n", events[i].description);
            return;
        } else if (events[i].time > target_time) {
            break;
        }
    }
    printf("Error: Target time not found.\n");
}

int main() {
    // Add some events
    add_event("The Big Bang", -13.8e9);
    add_event("The formation of Earth", -4.54e9);
    add_event("The extinction of dinosaurs", -6.5e7);
    add_event("The first human civilization", -1.2e4);
    add_event("The invention of time machine", time(NULL));

    // Time travel to some events
    time_travel(-1.2e4);
    time_travel(time(NULL));
    time_travel(1e10);

    return 0;
}