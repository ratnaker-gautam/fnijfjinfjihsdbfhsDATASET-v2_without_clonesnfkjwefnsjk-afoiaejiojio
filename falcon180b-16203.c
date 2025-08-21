//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_TYPE_START 1
#define EVENT_TYPE_END 2

struct event {
    int type;
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
};

void add_event(struct event *events, int num_events, int type, int year, int month, int day, int hour, int minute, int second) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Too many events\n");
        exit(1);
    }

    events[num_events].type = type;
    events[num_events].year = year;
    events[num_events].month = month;
    events[num_events].day = day;
    events[num_events].hour = hour;
    events[num_events].minute = minute;
    events[num_events].second = second;

    num_events++;
}

void print_events(struct event *events, int num_events) {
    printf("Events:\n");
    for (int i = 0; i < num_events; i++) {
        if (events[i].type == EVENT_TYPE_START) {
            printf("Start event at %04d-%02d-%02d %02d:%02d:%02d\n", events[i].year, events[i].month, events[i].day, events[i].hour, events[i].minute, events[i].second);
        } else if (events[i].type == EVENT_TYPE_END) {
            printf("End event at %04d-%02d-%02d %02d:%02d:%02d\n", events[i].year, events[i].month, events[i].day, events[i].hour, events[i].minute, events[i].second);
        }
    }
}

int main() {
    struct event events[MAX_EVENTS];
    int num_events = 0;

    add_event(events, num_events, EVENT_TYPE_START, 2021, 12, 31, 23, 59, 59);
    add_event(events, num_events, EVENT_TYPE_END, 2022, 1, 1, 0, 0, 0);

    print_events(events, num_events);

    return 0;
}