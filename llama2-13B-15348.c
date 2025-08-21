//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_STRING_LENGTH 256

typedef struct {
    int timestamp;
    char event_type;
    char message[MAX_STRING_LENGTH];
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int num_events;
} Log;

void add_event(Log *log, int timestamp, char event_type, char message[MAX_STRING_LENGTH]);
void print_log(Log *log);

int main() {
    Log log;
    log.num_events = 0;

    // Example events
    add_event(&log, 100, 'E', "King Arthur slew the dragon");
    add_event(&log, 200, 'P', "Princess Guinevere was kidnapped by Sir Lancelot");
    add_event(&log, 300, 'W', "Wizard Merlin defeated the dark sorcerer");

    print_log(&log);

    return 0;
}

void add_event(Log *log, int timestamp, char event_type, char message[MAX_STRING_LENGTH]) {
    Event new_event;
    new_event.timestamp = timestamp;
    new_event.event_type = event_type;
    strcpy(new_event.message, message);

    if (log->num_events == MAX_EVENTS) {
        // If the log is full, discard the oldest event
        log->events[0].timestamp = log->events[1].timestamp;
        log->events[0].event_type = log->events[1].event_type;
        strcpy(log->events[0].message, log->events[1].message);
        log->num_events--;
    }

    log->events[log->num_events] = new_event;
    log->num_events++;
}

void print_log(Log *log) {
    int i;
    for (i = 0; i < log->num_events; i++) {
        printf("Event %d: %c %s\n", log->events[i].timestamp, log->events[i].event_type, log->events[i].message);
    }
}