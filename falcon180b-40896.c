//Falcon-180B DATASET v1.0 Category: System event logger ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Struct to hold event data
typedef struct {
    char* event_type;
    char* event_message;
    time_t event_timestamp;
} Event;

// Function to log an event
void log_event(Event* event) {
    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        printf("Error: could not open event log file.\n");
        exit(1);
    }

    time_t current_time = time(NULL);
    char timestamp_string[26];
    strftime(timestamp_string, 26, "%Y-%m-%d %H:%M:%S", localtime(&current_time));

    fprintf(log_file, "%s - %s: %s\n", timestamp_string, event->event_type, event->event_message);

    fclose(log_file);
}

// Function to initialize an event with default values
void init_event(Event* event, char* event_type, char* event_message) {
    event->event_type = event_type;
    event->event_message = event_message;
    event->event_timestamp = time(NULL);
}

// Main function
int main() {
    Event event;
    init_event(&event, "Program start", "Exemplar event logger program hath begun.");
    log_event(&event);

    event.event_type = "Important message";
    event.event_message = "Hear ye, hear ye! The kingdom is under attack by the vile dragon Smaug!";
    event.event_timestamp = time(NULL);
    log_event(&event);

    event.event_type = "Warning";
    event.event_message = "Thine code may contain bugs. Pray, debug it posthaste!";
    event.event_timestamp = time(NULL);
    log_event(&event);

    event.event_type = "Error";
    event.event_message = "A fatal error hath occurred. The program must needs exit.";
    event.event_timestamp = time(NULL);
    log_event(&event);

    return 0;
}