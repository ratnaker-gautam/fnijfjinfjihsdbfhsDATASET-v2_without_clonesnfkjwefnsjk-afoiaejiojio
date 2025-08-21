//Falcon-180B DATASET v1.0 Category: System event logger ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define LOG_FILE "event.log"

typedef struct {
    char event[MAX_LOG_SIZE];
    time_t timestamp;
} LogEntry;

void log_event(char* event) {
    LogEntry entry;
    strncpy(entry.event, event, MAX_LOG_SIZE);
    entry.timestamp = time(NULL);

    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error: could not open log file\n");
        return;
    }

    fprintf(log_file, "%s - %ld\n", entry.event, entry.timestamp);
    fclose(log_file);
}

int main() {
    srand(time(NULL));

    int event_type = rand() % 5;

    switch (event_type) {
        case 0:
            log_event("System started");
            break;
        case 1:
            log_event("User logged in");
            break;
        case 2:
            log_event("File created");
            break;
        case 3:
            log_event("File deleted");
            break;
        case 4:
            log_event("System shutdown");
            break;
    }

    return 0;
}