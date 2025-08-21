//Falcon-180B DATASET v1.0 Category: System event logger ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/stat.h>

#define MAX_EVENTS 100
#define EVENT_FILE "event_log.txt"

typedef struct {
    char event_type[20];
    char event_description[80];
    time_t timestamp;
} event_t;

FILE *event_file;
int event_count = 0;

void init_event_file() {
    event_file = fopen(EVENT_FILE, "a");
    if (event_file == NULL) {
        printf("Error: Could not open event log file.\n");
        exit(EXIT_FAILURE);
    }
}

void log_event(const char *event_type, const char *event_description) {
    if (event_count >= MAX_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        return;
    }

    event_t event;
    strcpy(event.event_type, event_type);
    strcpy(event.event_description, event_description);
    event.timestamp = time(NULL);

    fprintf(event_file, "Event Type: %s\nEvent Description: %s\nTimestamp: %s\n\n", event.event_type, event.event_description, ctime(&event.timestamp));

    event_count++;
}

void close_event_file() {
    fclose(event_file);
}

int main() {
    init_event_file();

    log_event("System Startup", "The system has started up.");
    log_event("User Login", "John Doe has logged in.");
    log_event("File Deletion", "The file 'example.txt' has been deleted.");

    close_event_file();

    return 0;
}