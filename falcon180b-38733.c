//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_NAME_LEN 50
#define MAX_EVENT_DESCRIPTION_LEN 200
#define MAX_EVENT_DATE_LEN 20
#define MAX_EVENT_TIME_LEN 20

typedef struct {
    char name[MAX_EVENT_NAME_LEN];
    char description[MAX_EVENT_DESCRIPTION_LEN];
    char date[MAX_EVENT_DATE_LEN];
    char time[MAX_EVENT_TIME_LEN];
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int num_events;
} AppointmentScheduler;

void init_scheduler(AppointmentScheduler* scheduler) {
    scheduler->num_events = 0;
}

int add_event(AppointmentScheduler* scheduler, const char* name, const char* description, const char* date, const char* time) {
    if (scheduler->num_events >= MAX_EVENTS) {
        printf("Error: Too many events.\n");
        return -1;
    }

    Event event;
    strncpy(event.name, name, MAX_EVENT_NAME_LEN);
    strncpy(event.description, description, MAX_EVENT_DESCRIPTION_LEN);
    strncpy(event.date, date, MAX_EVENT_DATE_LEN);
    strncpy(event.time, time, MAX_EVENT_TIME_LEN);

    scheduler->events[scheduler->num_events] = event;
    scheduler->num_events++;

    return 0;
}

int view_events(AppointmentScheduler* scheduler) {
    if (scheduler->num_events == 0) {
        printf("No events scheduled.\n");
        return 0;
    }

    printf("Event Name\tDescription\tDate\tTime\n");
    for (int i = 0; i < scheduler->num_events; i++) {
        Event event = scheduler->events[i];
        printf("%s\t%s\t%s\t%s\n", event.name, event.description, event.date, event.time);
    }

    return 0;
}

int main() {
    AppointmentScheduler scheduler;
    init_scheduler(&scheduler);

    add_event(&scheduler, "Meeting with boss", "Discuss project progress", "2022-10-01", "10:00");
    add_event(&scheduler, "Lunch with friends", "Catch up over food", "2022-10-02", "12:30");
    add_event(&scheduler, "Doctor's appointment", "Checkup", "2022-10-03", "15:00");

    view_events(&scheduler);

    return 0;
}