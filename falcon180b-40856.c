//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_NAME_LEN 100
#define MAX_EVENT_DATA_LEN 1000

typedef struct {
    char name[MAX_EVENT_NAME_LEN];
    char data[MAX_EVENT_DATA_LEN];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int num_events = 0;

void add_event(const char* name, const char* data) {
    struct tm tm = {0};
    time_t now = time(NULL);
    localtime_r(&now, &tm);
    char timestamp_str[20];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", &tm);

    events[num_events].timestamp = now;
    strncpy(events[num_events].name, name, MAX_EVENT_NAME_LEN - 1);
    strncpy(events[num_events].data, data, MAX_EVENT_DATA_LEN - 1);
    events[num_events].name[MAX_EVENT_NAME_LEN - 1] = '\0';
    events[num_events].data[MAX_EVENT_DATA_LEN - 1] = '\0';

    printf("Added event: %s (%s)\n", events[num_events].name, timestamp_str);

    num_events++;
}

void print_events() {
    printf("Events:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s (%s)\n", events[i].name, ctime(&events[i].timestamp));
    }
}

void time_travel(time_t target_timestamp) {
    printf("Time traveling to %s...\n", ctime(&target_timestamp));

    // Remove events that happened after the target timestamp
    int new_num_events = 0;
    for (int i = 0; i < num_events; i++) {
        if (events[i].timestamp <= target_timestamp) {
            events[new_num_events] = events[i];
            new_num_events++;
        }
    }
    num_events = new_num_events;

    // Add events that happened before the target timestamp
    for (int i = 0; i < num_events; i++) {
        if (events[i].timestamp > target_timestamp) {
            add_event(events[i].name, events[i].data);
        }
    }
}

int main() {
    add_event("First event", "Hello, world!");
    add_event("Second event", "Time travel initiated.");

    print_events();

    time_travel(time(NULL) - 3600);

    print_events();

    return 0;
}