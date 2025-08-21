//Falcon-180B DATASET v1.0 Category: System event logger ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 1024

// Event structure
typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

// Function prototypes
void log_event(const char* event);
void print_events();

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Example events
    const char* events[] = {
        "Program started",
        "Memory allocated at 0x12345678",
        "File opened: /path/to/file.txt",
        "Network connection established with 192.168.0.1",
        "Error: Out of memory",
        "Warning: Disk space low",
        "Information: System idle for 5 minutes",
        "Debug: Variable x = 42"
    };

    int num_events = sizeof(events) / sizeof(events[0]);

    // Log random events
    for (int i = 0; i < num_events; i++) {
        int index = rand() % num_events;
        log_event(events[index]);
    }

    // Print all logged events
    print_events();

    return 0;
}

void log_event(const char* event) {
    Event e;
    strncpy(e.event, event, MAX_EVENT_SIZE);
    e.timestamp = time(NULL);

    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file!= NULL) {
        fprintf(log_file, "%s - %ld\n", e.event, e.timestamp);
        fclose(log_file);
    }
}

void print_events() {
    FILE* log_file = fopen("event_log.txt", "r");
    if (log_file!= NULL) {
        char line[MAX_EVENT_SIZE];
        while (fgets(line, MAX_EVENT_SIZE, log_file)!= NULL) {
            printf("%s", line);
        }
        fclose(log_file);
    } else {
        printf("No events logged.\n");
    }
}