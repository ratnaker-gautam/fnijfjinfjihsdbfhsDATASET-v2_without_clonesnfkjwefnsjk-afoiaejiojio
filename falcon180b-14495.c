//Falcon-180B DATASET v1.0 Category: System event logger ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 256
#define MAX_EVENT_NUM 1000
#define LOG_FILE "event_log.txt"

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

Event events[MAX_EVENT_NUM];
int event_num = 0;

void add_event(char* event) {
    strncpy(events[event_num].event, event, MAX_EVENT_SIZE);
    events[event_num].timestamp = time(NULL);
    event_num++;
}

void log_to_file() {
    FILE* log_file = fopen(LOG_FILE, "w");

    if (log_file == NULL) {
        printf("Error creating log file.\n");
        return;
    }

    for (int i = 0; i < event_num; i++) {
        fprintf(log_file, "%s - %s\n", events[i].event, ctime(&events[i].timestamp));
    }

    fclose(log_file);
}

int main() {
    add_event("Program started.");

    // Example events
    add_event("Variable initialized.");
    add_event("Function called.");
    add_event("Loop started.");
    add_event("Condition met.");
    add_event("Exception caught.");

    log_to_file();

    return 0;
}