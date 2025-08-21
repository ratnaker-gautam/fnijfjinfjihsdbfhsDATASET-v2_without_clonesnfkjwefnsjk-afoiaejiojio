//Falcon2-11B DATASET v1.0 Category: System event logger ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to store system event log data
typedef struct {
    int event_id;
    char event_name[100];
    char event_description[1000];
    int timestamp;
} EventLog;

// Define a function to log system events
void log_event(EventLog *event) {
    printf("Event ID: %d\n", event->event_id);
    printf("Event Name: %s\n", event->event_name);
    printf("Event Description: %s\n", event->event_description);
    printf("Timestamp: %d\n", event->timestamp);
    printf("\n");
}

// Define a function to add an event log entry to the log file
void add_event_log(EventLog *event) {
    FILE *log_file = fopen("event_log.txt", "a");
    if (log_file!= NULL) {
        fprintf(log_file, "%d\t%s\t%s\t%d\n", event->event_id, event->event_name, event->event_description, event->timestamp);
        fclose(log_file);
    } else {
        printf("Error: Unable to open event log file.\n");
    }
}

// Define a function to retrieve the latest event log entry
void get_latest_event_log() {
    FILE *log_file = fopen("event_log.txt", "r");
    if (log_file!= NULL) {
        char line[1000];
        while (fgets(line, sizeof(line), log_file)) {
            EventLog event;
            sscanf(line, "%d\t%s\t%s\t%d\n", &event.event_id, event.event_name, event.event_description, &event.timestamp);
            printf("Event ID: %d\n", event.event_id);
            printf("Event Name: %s\n", event.event_name);
            printf("Event Description: %s\n", event.event_description);
            printf("Timestamp: %d\n", event.timestamp);
            printf("\n");
        }
        fclose(log_file);
    } else {
        printf("Error: Unable to open event log file.\n");
    }
}

int main() {
    // Create an event log entry
    EventLog event;
    event.event_id = 1;
    strcpy(event.event_name, "System Boot");
    strcpy(event.event_description, "The system has booted up successfully.");
    event.timestamp = time(NULL);

    // Log the event
    log_event(&event);

    // Add the event log entry to the file
    add_event_log(&event);

    // Retrieve the latest event log entry
    get_latest_event_log();

    return 0;
}