//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <syslog.h>

#define EVENT_LEVEL_DEBUG  1
#define EVENT_LEVEL_INFO   2
#define EVENT_LEVEL_WARNING 3
#define EVENT_LEVEL_ERROR   4
#define EVENT_LEVEL_FATAL   5

#define MAX_EVENT_LENGTH 1024

typedef struct {
    int level;
    char message[MAX_EVENT_LENGTH];
} event_t;

void log_event(int level, const char *message) {
    event_t event;
    event.level = level;
    strncpy(event.message, message, MAX_EVENT_LENGTH);
    log_event_internal(level, event);
}

void log_event_internal(int level, event_t event) {
    switch (level) {
        case EVENT_LEVEL_DEBUG:
            printf("[DEBUG] %s\n", event.message);
            break;
        case EVENT_LEVEL_INFO:
            printf("[INFO ] %s\n", event.message);
            break;
        case EVENT_LEVEL_WARNING:
            printf("[WARNING] %s\n", event.message);
            break;
        case EVENT_LEVEL_ERROR:
            printf("[ERROR] %s\n", event.message);
            break;
        case EVENT_LEVEL_FATAL:
            printf("[FATAL] %s\n", event.message);
            abort();
            break;
        default:
            printf("[UNKNOWN] %s\n", event.message);
            break;
    }
}

int main() {
    log_event(EVENT_LEVEL_DEBUG, "Starting up");
    log_event(EVENT_LEVEL_INFO, "Ready to roll");
    log_event(EVENT_LEVEL_WARNING, "This is a warning");
    log_event(EVENT_LEVEL_ERROR, "This is an error");
    log_event(EVENT_LEVEL_FATAL, "Fatal error, shutting down");
    log_event(EVENT_LEVEL_DEBUG, "Shutting down");
    return 0;
}