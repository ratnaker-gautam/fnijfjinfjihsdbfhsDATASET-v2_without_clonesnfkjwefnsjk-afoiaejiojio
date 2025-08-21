//Falcon-180B DATASET v1.0 Category: System event logger ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 100
#define LOG_FILE "event.log"

typedef struct {
    char event_type[20];
    char event_description[80];
    time_t event_time;
} Event;

FILE *log_file;
int log_size = 0;

void init_log() {
    log_file = fopen(LOG_FILE, "a+");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }
}

void log_event(Event event) {
    if (log_size >= MAX_LOG_SIZE) {
        printf("Log is full, oldest event will be overwritten.\n");
        fseek(log_file, 0, SEEK_SET);
        fprintf(log_file, "Overwritten event: %s\n", event.event_description);
        fseek(log_file, 0, SEEK_END);
    }

    fprintf(log_file, "Event: %s\nDescription: %s\nTime: %s\n", event.event_type, event.event_description, ctime(&event.event_time));
    log_size++;
}

void close_log() {
    fclose(log_file);
}

int main() {
    init_log();

    Event event1 = {"Login", "User john logged in", time(NULL)};
    Event event2 = {"Logout", "User john logged out", time(NULL)};
    Event event3 = {"Error", "Failed to connect to database", time(NULL)};

    log_event(event1);
    log_event(event2);
    log_event(event3);

    close_log();

    return 0;
}