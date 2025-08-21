//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

#define MAX_EVENTS 1000
#define EVENT_LOG_FILE "event_log.txt"

typedef struct {
    char type[10];
    char message[100];
    time_t timestamp;
} Event;

FILE *event_log_file;
int event_count = 0;

void init_event_log() {
    event_log_file = fopen(EVENT_LOG_FILE, "w");
    if (event_log_file == NULL) {
        printf("Error: Could not open event log file.\n");
        exit(1);
    }
}

void log_event(char *type, char *message) {
    struct stat file_stat;
    fstat(fileno(event_log_file), &file_stat);
    if (file_stat.st_size >= MAX_EVENTS * sizeof(Event)) {
        printf("Warning: Event log file has reached maximum size.\n");
        return;
    }

    Event event;
    strcpy(event.type, type);
    strcpy(event.message, message);
    event.timestamp = time(NULL);

    fwrite(&event, sizeof(Event), 1, event_log_file);
    event_count++;

    printf("Logged event: %s - %s\n", type, message);
}

void close_event_log() {
    fclose(event_log_file);
}

int main() {
    init_event_log();

    log_event("INFO", "Program started");

    // Example events
    log_event("WARNING", "Low disk space");
    log_event("ERROR", "Network connection lost");
    log_event("DEBUG", "Variable value: 42");

    close_event_log();

    return 0;
}