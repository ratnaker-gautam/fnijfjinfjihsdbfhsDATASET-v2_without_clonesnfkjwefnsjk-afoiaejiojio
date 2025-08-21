//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_EVENT_LENGTH 1024
#define MAX_EVENT_COUNT 100

typedef struct {
    char *message;
    time_t timestamp;
} event_t;

event_t events[MAX_EVENT_COUNT];
int event_count = 0;

void log_event(const char *message) {
    char timestamp_str[30];
    struct tm *tm;

    time(NULL);
    tm = localtime(&time);
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", tm);

    events[event_count].message = message;
    events[event_count].timestamp = mktime(tm);
    event_count++;

    if (event_count == MAX_EVENT_COUNT) {
        printf("Surprise! Event buffer overflow! :O\n");
        event_count = 0;
    }
}

void print_events() {
    int i;

    for (i = 0; i < event_count; i++) {
        printf("Event %d: %s (%s)\n", i, events[i].message, ctime(&events[i].timestamp));
    }
}

int main() {
    log_event("Hello, world!");
    log_event("This is a test event!");
    log_event("Wow, this is a long event!");

    print_events();

    return 0;
}