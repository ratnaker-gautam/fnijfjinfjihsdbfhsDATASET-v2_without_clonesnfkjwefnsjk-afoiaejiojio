//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TIMELINES 100
#define MAX_EVENTS 1000

typedef struct {
    int id;
    char *description;
    time_t timestamp;
} Event;

typedef struct {
    int id;
    char *name;
    Event events[MAX_EVENTS];
    int num_events;
} Timeline;

Timeline timelines[MAX_TIMELINES];
int num_timelines = 0;

void create_timeline(char *name) {
    if (num_timelines >= MAX_TIMELINES) {
        printf("Error: Maximum number of timelines reached.\n");
        return;
    }

    Timeline *timeline = &timelines[num_timelines++];
    timeline->id = num_timelines;
    timeline->name = name;
    timeline->num_events = 0;
}

void add_event(int timeline_id, char *description) {
    Timeline *timeline = &timelines[timeline_id - 1];

    if (timeline->num_events >= MAX_EVENTS) {
        printf("Error: Maximum number of events reached for timeline %d.\n", timeline_id);
        return;
    }

    Event *event = &timeline->events[timeline->num_events++];
    event->id = timeline->num_events;
    event->description = description;
    event->timestamp = time(NULL);
}

void print_timeline(int timeline_id) {
    Timeline *timeline = &timelines[timeline_id - 1];

    printf("Timeline %d: %s\n", timeline_id, timeline->name);
    for (int i = 0; i < timeline->num_events; i++) {
        Event *event = &timeline->events[i];
        printf("  Event %d: %s (timestamp: %ld)\n", event->id, event->description, event->timestamp);
    }
}

void print_all_timelines() {
    for (int i = 0; i < num_timelines; i++) {
        print_timeline(i + 1);
    }
}

int main() {
    create_timeline("Timeline A");
    add_event(1, "Event A1: The beginning");
    add_event(1, "Event A2: The middle");
    add_event(1, "Event A3: The end");

    create_timeline("Timeline B");
    add_event(2, "Event B1: A new beginning");
    add_event(2, "Event B2: A different middle");
    add_event(2, "Event B3: A surprising end");

    print_all_timelines();

    return 0;
}