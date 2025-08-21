//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <syslog.h>
#include <time.h>

#define MAX_EVENTS 100

typedef struct event_log {
    time_t timestamp;
    char message[1024];
} event_log;

event_log events[MAX_EVENTS];
int num_events = 0;

void log_event(char *message) {
    if (num_events >= MAX_EVENTS) {
        fprintf(stderr, "Error: Event log full\n");
        return;
    }

    events[num_events].timestamp = time(NULL);
    strncpy(events[num_events].message, message, sizeof(events[num_events].message) - 1);
    num_events++;
}

void print_events() {
    for (int i = 0; i < num_events; i++) {
        printf("%s: %s\n", ctime(&events[i].timestamp), events[i].message);
    }
}

int main() {
    // Open the system log file
    openlog("my_app", LOG_PID | LOG_CONS, LOG_USER);

    // Log some events
    log_event("Application started");
    log_event("User logged in");
    log_event("File opened");
    log_event("Error occurred");

    // Print the events to the console
    print_events();

    // Close the system log file
    closelog();

    return 0;
}