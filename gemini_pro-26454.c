//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <syslog.h>

#define MAX_EVENT_MSG_SIZE 1024

// Custom event types
enum event_type {
    INFO,
    WARNING,
    ERROR,
    CRITICAL
};

// Custom event logger function
void log_event(enum event_type type, const char *msg) {
    // Convert event type to syslog priority
    int priority;
    switch (type) {
        case INFO:
            priority = LOG_INFO;
            break;
        case WARNING:
            priority = LOG_WARNING;
            break;
        case ERROR:
            priority = LOG_ERR;
            break;
        case CRITICAL:
            priority = LOG_CRIT;
            break;
        default:
            priority = LOG_INFO;
            break;
    }

    // Open syslog connection
    openlog("custom_event_logger", LOG_CONS | LOG_PID, LOG_USER);

    // Log event message
    syslog(priority, "%s", msg);

    // Close syslog connection
    closelog();
}

// Main program
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Generate random event messages
    char event_msg[MAX_EVENT_MSG_SIZE];
    for (int i = 0; i < 10; i++) {
        // Generate random event type
        enum event_type type = rand() % 4;

        // Generate random event message
        snprintf(event_msg, MAX_EVENT_MSG_SIZE, "Event %d: This is a %s event message.", i, type == INFO ? "info" : type == WARNING ? "warning" : type == ERROR ? "error" : "critical");

        // Log event message
        log_event(type, event_msg);
    }

    return 0;
}