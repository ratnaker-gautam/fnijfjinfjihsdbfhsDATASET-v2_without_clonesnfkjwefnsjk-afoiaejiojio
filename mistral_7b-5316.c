//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_MAX_SIZE 1024
#define LOG_FILE "event.log"

typedef struct LogEntry {
    char timestamp[32];
    char message[LOG_MAX_SIZE];
} LogEntry;

void log_event(const char *message) {
    FILE *log_file = fopen(LOG_FILE, "a");
    time_t now;
    struct tm *local_time;
    LogEntry log_entry;

    if (log_file == NULL) {
        fprintf(stderr, "Could not open log file %s\n", LOG_FILE);
        return;
    }

    time(&now);
    local_time = localtime(&now);

    strftime(log_entry.timestamp, sizeof(log_entry.timestamp), "%Y-%m-%d %H:%M:%S", local_time);

    strcpy(log_entry.message, log_entry.timestamp);
    strcat(log_entry.message, " - ");
    strcat(log_entry.message, message);

    fwrite(&log_entry, sizeof(LogEntry), 1, log_file);
    fclose(log_file);

    printf("[%s] %s\n", log_entry.timestamp, message);
}

int main(void) {
    int i;
    char event_message[LOG_MAX_SIZE];

    for (i = 0; i < 10; i++) {
        sprintf(event_message, "Event number %d occurred at %s", i, time(NULL));
        log_event(event_message);
        sleep(1);
    }

    return EXIT_SUCCESS;
}