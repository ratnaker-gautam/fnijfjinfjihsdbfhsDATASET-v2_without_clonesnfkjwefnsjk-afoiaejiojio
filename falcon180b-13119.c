//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int start_time;
    int end_time;
} event_t;

void print_event(event_t *event) {
    printf("Name: %s\n", event->name);
    printf("Description: %s\n", event->description);
    printf("Start time: %d\n", event->start_time);
    printf("End time: %d\n", event->end_time);
    printf("\n");
}

int compare_events(event_t *event1, event_t *event2) {
    return event1->start_time - event2->start_time;
}

void add_event(event_t *events, int num_events, char *name, char *description, int start_time, int end_time) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        return;
    }

    strncpy(events[num_events].name, name, MAX_NAME_LENGTH);
    strncpy(events[num_events].description, description, MAX_DESCRIPTION_LENGTH);
    events[num_events].start_time = start_time;
    events[num_events].end_time = end_time;

    num_events++;
}

void sort_events(event_t *events, int num_events) {
    qsort(events, num_events, sizeof(event_t), compare_events);
}

void print_schedule(event_t *events, int num_events) {
    printf("Schedule:\n");
    for (int i = 0; i < num_events; i++) {
        print_event(&events[i]);
    }
}

int main() {
    event_t events[MAX_EVENTS];
    int num_events = 0;

    add_event(events, num_events, "Meeting", "Discuss project progress", 900, 1200);
    add_event(events, num_events, "Lunch", "Grab a bite to eat", 1200, 1300);
    add_event(events, num_events, "Appointment", "Visit the dentist", 1400, 1500);
    add_event(events, num_events, "Meeting", "Discuss marketing strategy", 1500, 1700);

    sort_events(events, num_events);
    print_schedule(events, num_events);

    return 0;
}