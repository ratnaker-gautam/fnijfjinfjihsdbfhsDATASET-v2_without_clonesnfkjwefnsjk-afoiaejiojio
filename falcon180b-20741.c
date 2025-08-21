//Falcon-180B DATASET v1.0 Category: System event logger ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <syslog.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_EVENTS 100

struct event {
    char log_level[10];
    char message[MAX_LINE_LENGTH];
    time_t timestamp;
};

int main() {
    // Open syslog connection
    openlog("event_logger", LOG_PID, LOG_USER);

    // Loop to read log events
    int num_events = 0;
    struct event events[MAX_NUM_EVENTS];
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, stdin)) {
        // Check if we've reached the maximum number of events
        if (num_events >= MAX_NUM_EVENTS) {
            break;
        }

        // Parse log event from line
        char *log_level = strtok(line, " ");
        char *message = strtok(NULL, " ");
        if (log_level == NULL || message == NULL) {
            continue;
        }

        // Set event data
        strncpy(events[num_events].log_level, log_level, sizeof(events[num_events].log_level));
        strncpy(events[num_events].message, message, sizeof(events[num_events].message));
        events[num_events].timestamp = time(NULL);

        // Increment event counter
        ++num_events;
    }

    // Close syslog connection
    closelog();

    // Write events to syslog
    for (int i = 0; i < num_events; ++i) {
        syslog(LOG_INFO, "%.10s - %.512s", events[i].log_level, events[i].message);
    }

    return 0;
}