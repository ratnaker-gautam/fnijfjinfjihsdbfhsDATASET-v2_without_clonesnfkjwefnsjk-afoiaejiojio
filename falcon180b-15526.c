//Falcon-180B DATASET v1.0 Category: System event logger ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_LENGTH 512
#define MAX_EVENTS 1000

// Event structure
typedef struct {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

// Function prototypes
void log_event(const char* message);
void print_events();

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Simulate some events
    for (int i = 0; i < 10; i++) {
        char message[MAX_EVENT_LENGTH];
        sprintf(message, "Event %d", i);
        log_event(message);
    }

    // Print all logged events
    print_events();

    return 0;
}

void log_event(const char* message) {
    Event event;
    strncpy(event.message, message, MAX_EVENT_LENGTH);
    event.timestamp = time(NULL);

    // Add event to log
    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    fprintf(log_file, "%s - %ld\n", event.message, event.timestamp);
    fclose(log_file);
}

void print_events() {
    FILE* log_file = fopen("event_log.txt", "r");
    if (log_file == NULL) {
        printf("No events logged.\n");
        return;
    }

    Event events[MAX_EVENTS];
    int num_events = 0;

    while (fscanf(log_file, "%s - %ld\n", events[num_events].message, &events[num_events].timestamp)!= EOF) {
        num_events++;
        if (num_events == MAX_EVENTS) {
            break;
        }
    }

    fclose(log_file);

    printf("Logged events:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", events[i].message, ctime(&events[i].timestamp));
    }
}