//Falcon-180B DATASET v1.0 Category: System event logger ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_LENGTH 256
#define MAX_EVENT_NUMBER 1000
#define MAX_EVENT_FILE_SIZE (MAX_EVENT_NUMBER * sizeof(event_t))

typedef struct {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} event_t;

event_t events[MAX_EVENT_NUMBER];
int event_count = 0;
FILE *event_file;

void init_event_file() {
    event_file = fopen("events.log", "wb");
    if (!event_file) {
        printf("Error: Failed to open event file.\n");
        exit(1);
    }
}

void log_event(const char *message) {
    if (event_count >= MAX_EVENT_NUMBER) {
        printf("Warning: Event buffer is full.\n");
        return;
    }

    strncpy(events[event_count].message, message, MAX_EVENT_LENGTH);
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void flush_event_buffer() {
    if (event_count == 0) {
        return;
    }

    fseek(event_file, 0, SEEK_SET);
    fwrite(events, sizeof(event_t), event_count, event_file);
    fflush(event_file);
    event_count = 0;
}

int main() {
    init_event_file();

    log_event("Program started.");

    for (int i = 0; i < 5; i++) {
        printf("Logging event %d...\n", i+1);
        log_event(sprintf("Event %d", i+1));
        sleep(1);
    }

    flush_event_buffer();

    printf("Program finished.\n");

    return 0;
}