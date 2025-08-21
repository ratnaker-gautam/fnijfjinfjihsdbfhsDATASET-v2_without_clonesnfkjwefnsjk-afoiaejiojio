//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <sys/timeb.h>

#define MAX_EVENTS 1000
#define MAX_LOG_ENTRIES 10000

typedef struct {
    char *name;
    char *description;
    int code;
} event_t;

typedef struct {
    time_t timestamp;
    int event_code;
    char *description;
} log_entry_t;

event_t events[MAX_EVENTS];
log_entry_t log[MAX_LOG_ENTRIES];
int num_events = 0, num_logs = 0;

void add_event(char *name, char *description, int code) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        return;
    }
    event_t *event = &events[num_events++];
    event->name = strdup(name);
    event->description = strdup(description);
    event->code = code;
}

void log_event(int event_code, char *description) {
    if (num_logs >= MAX_LOG_ENTRIES) {
        printf("Error: Maximum number of log entries reached.\n");
        return;
    }
    log_entry_t *entry = &log[num_logs++];
    entry->timestamp = time(NULL);
    entry->event_code = event_code;
    entry->description = strdup(description);
}

void print_log() {
    if (num_logs == 0) {
        printf("No events logged.\n");
        return;
    }
    printf("Log:\n");
    printf("--------------------\n");
    printf("Timestamp\tEvent Code\tDescription\n");
    printf("--------------------\n");
    for (int i = 0; i < num_logs; i++) {
        log_entry_t *entry = &log[i];
        printf("%-20ld\t%d\t%s\n", entry->timestamp, entry->event_code, entry->description);
    }
}

int main() {
    add_event("Login", "User logged in", 1);
    add_event("Logout", "User logged out", 2);
    add_event("Error", "An error occurred", 3);

    log_event(1, "User JohnDoe logged in");
    log_event(2, "User JohnDoe logged out");
    log_event(3, "Error: Invalid input");

    print_log();

    return 0;
}