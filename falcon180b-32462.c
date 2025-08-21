//Falcon-180B DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

#define MAX_EVENTS 1000
#define EVENT_LOG_FILE "event_log.txt"

typedef struct {
    char event_type[20];
    char event_description[200];
    time_t event_timestamp;
} Event;

FILE *event_log_file;
int event_count = 0;

void init_event_log() {
    event_log_file = fopen(EVENT_LOG_FILE, "a");
    if (event_log_file == NULL) {
        printf("Error opening event log file\n");
        exit(1);
    }
}

void write_event(Event event) {
    fprintf(event_log_file, "Event Type: %s\nEvent Description: %s\nEvent Timestamp: %s\n", event.event_type, event.event_description, ctime(&event.event_timestamp));
    event_count++;
}

void close_event_log() {
    fclose(event_log_file);
}

int get_event_count() {
    return event_count;
}

int main() {
    init_event_log();

    // Example events
    Event event1 = {"Login", "User JohnDoe logged in", time(NULL)};
    Event event2 = {"Logout", "User JohnDoe logged out", time(NULL)};
    Event event3 = {"Error", "Database connection failed", time(NULL)};

    write_event(event1);
    write_event(event2);
    write_event(event3);

    close_event_log();

    printf("Total events logged: %d\n", get_event_count());

    return 0;
}