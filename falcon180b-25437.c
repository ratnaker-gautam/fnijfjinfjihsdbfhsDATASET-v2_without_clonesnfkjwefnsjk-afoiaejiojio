//Falcon-180B DATASET v1.0 Category: System event logger ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENT_LOG_SIZE 1000
#define EVENT_LOG_FILE "event_log.txt"

typedef struct {
    time_t timestamp;
    char event_type[50];
    char event_message[100];
} EventLogEntry;

int main() {
    FILE *event_log_file;
    EventLogEntry event_log[MAX_EVENT_LOG_SIZE];
    int event_log_size = 0;
    int event_log_index = 0;

    // Open the event log file
    event_log_file = fopen(EVENT_LOG_FILE, "w");
    if (event_log_file == NULL) {
        printf("Error opening event log file.\n");
        exit(1);
    }

    // Initialize the event log
    event_log[event_log_index].timestamp = time(NULL);
    strcpy(event_log[event_log_index].event_type, "Program Start");
    strcpy(event_log[event_log_index].event_message, "Program started at");
    sprintf(event_log[event_log_index].event_message + strlen(event_log[event_log_index].event_message), "%s", ctime(&event_log[event_log_index].timestamp));
    event_log_size++;
    event_log_index++;

    // Main event loop
    while (1) {
        // Check if the event log is full
        if (event_log_size == MAX_EVENT_LOG_SIZE) {
            printf("Event log is full. Exiting program.\n");
            fclose(event_log_file);
            exit(0);
        }

        // Wait for an event
        printf("Waiting for event...\n");
        sleep(1);

        // Log the event
        event_log[event_log_index].timestamp = time(NULL);
        strcpy(event_log[event_log_index].event_type, "Event");
        strcpy(event_log[event_log_index].event_message, "Event occurred at");
        sprintf(event_log[event_log_index].event_message + strlen(event_log[event_log_index].event_message), "%s", ctime(&event_log[event_log_index].timestamp));
        event_log_size++;
        event_log_index++;

        // Write the event log to file
        fseek(event_log_file, 0, SEEK_SET);
        for (int i = 0; i < event_log_size; i++) {
            fprintf(event_log_file, "%s\n", event_log[i].event_message);
        }
    }

    return 0;
}