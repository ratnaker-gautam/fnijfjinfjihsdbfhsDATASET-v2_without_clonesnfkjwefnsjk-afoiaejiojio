//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_NAME 50
#define MAX_EVENT_DATE 20
#define MAX_EVENT_TIME 20

struct event {
    char name[MAX_EVENT_NAME];
    char date[MAX_EVENT_DATE];
    char time[MAX_EVENT_TIME];
    int duration; // in minutes
    int status; // 0 = not scheduled, 1 = scheduled
};

void print_event(struct event* event) {
    printf("Name: %s\n", event->name);
    printf("Date: %s\n", event->date);
    printf("Time: %s\n", event->time);
    printf("Duration: %d minutes\n", event->duration);
    printf("Status: %s\n", event->status == 0? "Not scheduled" : "Scheduled");
}

void print_events(struct event* events, int num_events) {
    printf("Upcoming events:\n");
    for (int i = 0; i < num_events; i++) {
        print_event(&events[i]);
    }
}

int compare_events(const void* a, const void* b) {
    struct event* event1 = (struct event*)a;
    struct event* event2 = (struct event*)b;
    return strcmp(event1->date, event2->date);
}

void schedule_event(struct event* events, int num_events, char* name, char* date, char* time, int duration) {
    printf("Scheduling event: %s\n", name);
    for (int i = 0; i < num_events; i++) {
        if (strcmp(events[i].name, name) == 0) {
            printf("Event already scheduled.\n");
            return;
        }
    }
    if (num_events >= MAX_EVENTS) {
        printf("Cannot schedule more than %d events.\n", MAX_EVENTS);
        return;
    }
    strcpy(events[num_events].name, name);
    strcpy(events[num_events].date, date);
    strcpy(events[num_events].time, time);
    events[num_events].duration = duration;
    events[num_events].status = 1;
    num_events++;
}

void unschedule_event(struct event* events, int num_events, char* name) {
    for (int i = 0; i < num_events; i++) {
        if (strcmp(events[i].name, name) == 0) {
            printf("Unscheduling event: %s\n", name);
            events[i].status = 0;
        }
    }
}

int main() {
    srand(time(NULL));
    struct event events[MAX_EVENTS];
    int num_events = 0;

    while (num_events < MAX_EVENTS) {
        char name[MAX_EVENT_NAME];
        sprintf(name, "Event %d", num_events + 1);
        schedule_event(events, num_events, name, "2022-12-31", "12:00:00", rand() % 60 + 1);
        num_events++;
    }

    qsort(events, num_events, sizeof(struct event), compare_events);

    print_events(events, num_events);

    return 0;
}