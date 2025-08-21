//Falcon-180B DATASET v1.0 Category: System event logger ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define LOG_FILE "event_log.txt"

typedef struct {
    char event_type[50];
    char event_description[200];
    time_t timestamp;
} LogEntry;

FILE *log_file;
int log_count = 0;

void init_logger() {
    log_file = fopen(LOG_FILE, "w");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }
}

void log_event(char *event_type, char *event_description) {
    if (log_count >= MAX_LOG_SIZE) {
        printf("Warning: Log is full. Oldest entry will be overwritten.\n");
        rewind(log_file);
        ftruncate(fileno(log_file), 0);
    }

    LogEntry entry = {
       .event_type = event_type,
       .event_description = event_description,
       .timestamp = time(NULL)
    };

    fprintf(log_file, "%s - %s\n", ctime(&entry.timestamp), entry.event_description);
    log_count++;
}

void close_logger() {
    fclose(log_file);
}

int main() {
    init_logger();

    log_event("INFO", "Logger initialized");
    log_event("WARNING", "System running low on memory");
    log_event("ERROR", "Critical file not found");

    close_logger();

    return 0;
}