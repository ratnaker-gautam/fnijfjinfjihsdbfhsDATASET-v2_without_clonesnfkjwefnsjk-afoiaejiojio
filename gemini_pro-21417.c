//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100

struct Event {
    int year;
    int month;
    int day;
    char *description;
};

struct Timeline {
    int num_events;
    struct Event events[MAX_EVENTS];
};

struct Timeline *create_timeline() {
    struct Timeline *timeline = malloc(sizeof(struct Timeline));
    if (timeline == NULL) {
        return NULL;
    }

    timeline->num_events = 0;

    return timeline;
}

void free_timeline(struct Timeline *timeline) {
    for (int i = 0; i < timeline->num_events; i++) {
        free(timeline->events[i].description);
    }

    free(timeline);
}

int add_event(struct Timeline *timeline, int year, int month, int day, char *description) {
    if (timeline->num_events == MAX_EVENTS) {
        return -1;
    }

    struct Event *event = &timeline->events[timeline->num_events++];
    event->year = year;
    event->month = month;
    event->day = day;
    event->description = strdup(description);

    return 0;
}

void print_timeline(struct Timeline *timeline) {
    for (int i = 0; i < timeline->num_events; i++) {
        struct Event *event = &timeline->events[i];
        printf("%d-%d-%d: %s\n", event->year, event->month, event->day, event->description);
    }
}

int main() {
    // Create a new timeline
    struct Timeline *timeline = create_timeline();
    if (timeline == NULL) {
        fprintf(stderr, "Error: could not create timeline\n");
        return EXIT_FAILURE;
    }

    // Add some events to the timeline
    add_event(timeline, 1985, 3, 26, "I was born");
    add_event(timeline, 1995, 9, 1, "I started school");
    add_event(timeline, 2005, 6, 15, "I graduated from high school");
    add_event(timeline, 2010, 12, 15, "I graduated from college");
    add_event(timeline, 2015, 7, 1, "I got my first job");
    add_event(timeline, 2020, 3, 13, "The COVID-19 pandemic began");

    // Print the timeline
    print_timeline(timeline);

    // Free the timeline
    free_timeline(timeline);

    return EXIT_SUCCESS;
}