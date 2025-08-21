//Falcon-180B DATASET v1.0 Category: System event logger ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000
#define EVENT_FILE "events.log"

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

void log_event(const char* event) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer full, discarding event.\n");
        return;
    }

    strncpy(events[event_count].event, event, MAX_EVENT_SIZE);
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void write_events_to_file() {
    FILE* file = fopen(EVENT_FILE, "w");
    if (!file) {
        printf("Failed to open events file for writing.\n");
        return;
    }

    for (int i = 0; i < event_count; i++) {
        fprintf(file, "%s - %ld\n", events[i].event, events[i].timestamp);
    }

    fclose(file);
}

int main() {
    printf("Event Logger starting...\n");

    if (access(EVENT_FILE, F_OK)!= -1) {
        printf("Events file exists, appending new events.\n");
    } else {
        printf("Events file not found, creating new file.\n");
        int fd = open(EVENT_FILE, O_CREAT | O_WRONLY, 0644);
        if (fd == -1) {
            printf("Failed to create events file.\n");
            return 1;
        }
        close(fd);
    }

    while (1) {
        char input[MAX_EVENT_SIZE];
        printf("Enter an event (max %d characters): ", MAX_EVENT_SIZE - 1);
        fgets(input, MAX_EVENT_SIZE, stdin);

        if (strlen(input) == 0) {
            continue;
        }

        log_event(input);
        write_events_to_file();
    }

    return 0;
}