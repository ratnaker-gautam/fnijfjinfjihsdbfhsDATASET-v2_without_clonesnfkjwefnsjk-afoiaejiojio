//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_EVENT_LENGTH 1024
#define MAX_EVENT_COUNT 1000

typedef struct {
    char timestamp[20];
    char event_type[20];
    char event_data[1024];
} event_t;

event_t events[MAX_EVENT_COUNT];
int event_count = 0;

void log_event(const char *type, const char *data) {
    char timestamp[20];
    time_t now = time(NULL);
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));

    event_t new_event = {
        timestamp,
        type,
        data
    };

    if (event_count >= MAX_EVENT_COUNT) {
        // If the event queue is full, overwrite the oldest event
        int oldest_index = 0;
        for (int i = 1; i < MAX_EVENT_COUNT; i++) {
            if (strcmp(events[i].timestamp, events[oldest_index].timestamp) < 0) {
                oldest_index = i;
            }
        }
        memcpy(&events[oldest_index], &new_event, sizeof(event_t));
    } else {
        memcpy(&events[event_count], &new_event, sizeof(event_t));
        event_count++;
    }
}

void print_events() {
    for (int i = 0; i < event_count; i++) {
        printf("%s (%s): %s\n", events[i].timestamp, events[i].event_type, events[i].event_data);
    }
}

int main() {
    log_event("System startup", "Hello, world!");
    log_event("User login", "John Doe");
    log_event("User logout", "Jane Doe");
    log_event("Error occurred", "Division by zero");

    print_events();

    return 0;
}