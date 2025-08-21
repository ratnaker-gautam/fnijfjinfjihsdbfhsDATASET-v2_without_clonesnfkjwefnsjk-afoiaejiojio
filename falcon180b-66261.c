//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_NAME_LENGTH 50
#define EVENT_DESCRIPTION_LENGTH 200

typedef struct {
    char name[EVENT_NAME_LENGTH];
    char description[EVENT_DESCRIPTION_LENGTH];
    time_t start_time;
    time_t end_time;
} Event;

void print_event(Event event) {
    printf("Name: %s\n", event.name);
    printf("Description: %s\n", event.description);
    printf("Start Time: %s\n", ctime(&event.start_time));
    printf("End Time: %s\n", ctime(&event.end_time));
}

void add_event(Event* events, int num_events, char* name, char* description, time_t start_time, time_t end_time) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Max number of events reached.\n");
        return;
    }

    strcpy(events[num_events].name, name);
    strcpy(events[num_events].description, description);
    events[num_events].start_time = start_time;
    events[num_events].end_time = end_time;

    num_events++;
}

void delete_event(Event* events, int num_events, int event_index) {
    if (event_index >= num_events || event_index < 0) {
        printf("Error: Invalid event index.\n");
        return;
    }

    for (int i = event_index; i < num_events - 1; i++) {
        events[i] = events[i + 1];
    }

    num_events--;
}

void view_events(Event* events, int num_events) {
    printf("Events:\n");
    for (int i = 0; i < num_events; i++) {
        print_event(events[i]);
    }
}

int main() {
    Event events[MAX_EVENTS];
    int num_events = 0;

    add_event(events, num_events, "Meeting with Boss", "Discuss project progress", 1620000000, 1620000200);
    add_event(events, num_events, "Lunch with Friends", "Catch up over food", 1620002000, 1620004000);
    add_event(events, num_events, "Doctor's Appointment", "Annual check-up", 1620008000, 1620010000);

    view_events(events, num_events);

    delete_event(events, num_events, 1);

    view_events(events, num_events);

    return 0;
}