//Falcon-180B DATASET v1.0 Category: System event logger ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define LOG_FILE "event_log.txt"

typedef struct {
    char event_type[20];
    char event_description[80];
    time_t timestamp;
} event_t;

FILE* log_file;
event_t log[MAX_LOG_SIZE];
int log_size = 0;

void init_log() {
    log_file = fopen(LOG_FILE, "a+");
    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }
}

void write_log_entry(event_t event) {
    fprintf(log_file, "%s|%s|%ld\n", event.event_type, event.event_description, event.timestamp);
    fflush(log_file);
}

void read_log_entries() {
    rewind(log_file);
    while (!feof(log_file)) {
        event_t event;
        fscanf(log_file, "%s|%s|%ld", event.event_type, event.event_description, &event.timestamp);
        printf("%s|%s|%s\n", event.event_type, event.event_description, ctime(&event.timestamp));
    }
}

int main() {
    init_log();

    // Example log entries
    event_t event1 = {"Login", "User JohnDoe logged in", time(NULL)};
    event_t event2 = {"Logout", "User JohnDoe logged out", time(NULL)};
    event_t event3 = {"Error", "Database connection failed", time(NULL)};

    write_log_entry(event1);
    write_log_entry(event2);
    write_log_entry(event3);

    read_log_entries();

    fclose(log_file);
    return 0;
}