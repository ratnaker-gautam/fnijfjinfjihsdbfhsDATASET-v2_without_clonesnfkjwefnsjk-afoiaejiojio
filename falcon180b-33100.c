//Falcon-180B DATASET v1.0 Category: System event logger ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <syslog.h>

// Define the maximum number of events to log
#define MAX_EVENTS 100

// Define the event structure
typedef struct {
    char *message;
    time_t timestamp;
} Event;

// Initialize the event log
void init_event_log() {
    openlog("event_logger", LOG_PID, LOG_USER);
    syslog(LOG_NOTICE, "Event logger started");
}

// Log an event
void log_event(const char *message) {
    Event event;
    struct tm tm;
    time_t now;

    // Get the current time
    time(&now);
    localtime_r(&now, &tm);

    // Format the timestamp as a string
    char timestamp_str[sizeof("YYYY-MM-DD HH:MM:SS")];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", &tm);

    // Copy the message and timestamp into the event structure
    event.message = strdup(message);
    event.timestamp = now;

    // Log the event
    syslog(LOG_INFO, "Event: %s (%s)", event.message, timestamp_str);
}

// Close the event log
void close_event_log() {
    closelog();
    syslog(LOG_NOTICE, "Event logger stopped");
}

// Main function
int main() {
    int i;

    // Initialize the event log
    init_event_log();

    // Log some events
    for (i = 0; i < MAX_EVENTS; i++) {
        char message[64];
        snprintf(message, sizeof(message), "Event %d", i);
        log_event(message);
        sleep(1);
    }

    // Close the event log
    close_event_log();

    return 0;
}