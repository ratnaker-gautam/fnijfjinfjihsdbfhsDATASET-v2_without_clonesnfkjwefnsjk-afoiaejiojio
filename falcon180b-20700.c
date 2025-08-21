//Falcon-180B DATASET v1.0 Category: System event logger ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100

struct event {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
};

int num_events = 0;
struct event events[MAX_EVENTS];

void log_event(char* message) {
    time_t now = time(NULL);

    if (num_events >= MAX_EVENTS) {
        printf("Event buffer full.\n");
        return;
    }

    strncpy(events[num_events].message, message, MAX_EVENT_LENGTH);
    events[num_events].timestamp = now;
    num_events++;
}

void print_events() {
    printf("Event log:\n");
    printf("--------------------\n");

    for (int i = 0; i < num_events; i++) {
        printf("%s (%ld)\n", events[i].message, events[i].timestamp);
    }

    printf("--------------------\n");
}

int main() {
    // Example usage
    log_event("Program started.");
    log_event("User logged in.");
    log_event("File saved.");
    log_event("Program exited.");

    print_events();

    return 0;
}