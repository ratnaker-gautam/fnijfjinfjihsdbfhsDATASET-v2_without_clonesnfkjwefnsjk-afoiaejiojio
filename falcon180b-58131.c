//Falcon-180B DATASET v1.0 Category: System event logger ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

#define MAX_LOG_SIZE 10000
#define MAX_EVENT_SIZE 512

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

typedef struct {
    FILE *file;
    char path[1024];
    int size;
} Log;

void init_log(Log *log, const char *path) {
    strcpy(log->path, path);
    log->file = fopen(log->path, "a");
    if (log->file == NULL) {
        printf("Error opening log file: %s\n", log->path);
        exit(1);
    }
    log->size = 0;
}

void close_log(Log *log) {
    if (log->file!= NULL) {
        fclose(log->file);
        log->file = NULL;
    }
}

int write_event(Log *log, const char *event) {
    Event e;
    strncpy(e.event, event, MAX_EVENT_SIZE);
    e.timestamp = time(NULL);

    if (log->size >= MAX_LOG_SIZE) {
        printf("Log file is full, deleting old events...\n");
        rewind(log->file);
        while (fgets(e.event, MAX_EVENT_SIZE, log->file)!= NULL) {
            if (strlen(e.event) > 0) {
                fprintf(stdout, "Deleted event: %s\n", e.event);
            }
        }
        fseek(log->file, 0L, SEEK_SET);
        log->size = 0;
    }

    fprintf(log->file, "%s %ld\n", e.event, e.timestamp);
    log->size++;

    return 0;
}

int main() {
    Log log;
    init_log(&log, "event_log.txt");

    while (1) {
        char event[MAX_EVENT_SIZE];
        printf("Enter event: ");
        fgets(event, MAX_EVENT_SIZE, stdin);

        if (write_event(&log, event)!= 0) {
            printf("Error writing event to log file\n");
        }
    }

    close_log(&log);
    return 0;
}