//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_LENGTH 100

typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} Time;

typedef struct {
    Time time;
    int event_id;
    char event[MAX_EVENT_LENGTH];
} Event;

int num_events = 0;
Event events[MAX_EVENTS];

void add_event(Time time, char* event) {
    events[num_events].time = time;
    strncpy(events[num_events].event, event, MAX_EVENT_LENGTH);
    events[num_events].event_id = num_events;
    num_events++;
}

void print_events() {
    for (int i = 0; i < num_events; i++) {
        printf("%d. %04d-%02d-%02d %02d:%02d:%02d - %s\n", i+1, events[i].time.year, events[i].time.month, events[i].time.day, events[i].time.hour, events[i].time.minute, events[i].time.second, events[i].event);
    }
}

int main() {
    srand(time(NULL));
    int num_random_events = rand() % 10 + 1;
    for (int i = 0; i < num_random_events; i++) {
        Time time;
        time.year = rand() % 1000 + 1;
        time.month = rand() % 12 + 1;
        time.day = rand() % 28 + 1;
        time.hour = rand() % 24;
        time.minute = rand() % 60;
        time.second = rand() % 60;
        char event[MAX_EVENT_LENGTH];
        sprintf(event, "Event %d", i+1);
        add_event(time, event);
    }
    print_events();
    return 0;
}