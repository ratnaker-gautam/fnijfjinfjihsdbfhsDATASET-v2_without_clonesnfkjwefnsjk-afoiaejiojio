//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_TIME_STEPS 1000

typedef struct {
    int time;
    char *description;
} Event;

typedef struct {
    int num_events;
    Event events[MAX_EVENTS];
} Timeline;

void add_event(Timeline *timeline, int time, char *description) {
    if (timeline->num_events < MAX_EVENTS) {
        timeline->events[timeline->num_events].time = time;
        timeline->events[timeline->num_events].description = description;
        timeline->num_events++;
    }
}

void print_timeline(Timeline *timeline) {
    for (int i = 0; i < timeline->num_events; i++) {
        printf("%d: %s\n", timeline->events[i].time, timeline->events[i].description);
    }
}

int main() {
    // Create a timeline
    Timeline timeline;
    timeline.num_events = 0;

    // Add some events to the timeline
    add_event(&timeline, 1985, "I was born.");
    add_event(&timeline, 2000, "I graduated from high school.");
    add_event(&timeline, 2004, "I graduated from college.");
    add_event(&timeline, 2008, "I got my first job.");
    add_event(&timeline, 2012, "I got married.");
    add_event(&timeline, 2015, "I had my first child.");
    add_event(&timeline, 2018, "I started my own business.");

    // Print the timeline
    print_timeline(&timeline);

    // Simulate time travel
    int current_time = 2020;
    while (current_time > 1985) {
        // Get a random event from the timeline
        int event_index = rand() % timeline.num_events;
        Event event = timeline.events[event_index];

        // If the event is in the past, travel back to that time
        if (event.time < current_time) {
            current_time = event.time;
            printf("Time travel: %d: %s\n", current_time, event.description);
        }
    }

    return 0;
}