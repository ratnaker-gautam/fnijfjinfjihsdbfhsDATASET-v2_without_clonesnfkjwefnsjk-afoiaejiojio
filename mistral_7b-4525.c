//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "event_logger.log"
#define MAX_EVENT_SIZE 256
#define MAX_NUM_EVENTS 1000

// Custom event structure
typedef struct {
    time_t timestamp;
    char event_type[32];
    char event_description[MAX_EVENT_SIZE];
} Event;

// Global variables
Event events[MAX_NUM_EVENTS];
int num_events = 0;

// Function to write an event to the log file
void log_event(const char* event_type, const char* event_description) {
    if (num_events >= MAX_NUM_EVENTS) {
        printf("Error: Log file is full.\n");
        return;
    }

    time_t current_time = time(NULL);
    events[num_events].timestamp = current_time;
    strcpy(events[num_events].event_type, event_type);
    strcpy(events[num_events].event_description, event_description);

    num_events++;

    // Write the event to the log file
    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return;
    }

    char timestamp_str[20];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", localtime(&current_time));
    fprintf(log_file, "%s [%s] %s: %s\n", timestamp_str, event_type, event_description, event_description + strlen(event_description) - strlen(strchr(event_description, '\n')));

    fclose(log_file);
}

int main() {
    // Initialize the logger
    log_event("System Started", "The system has been started.");

    // Example usage
    log_event("User Logged In", "User 'John Doe' has logged in.");
    log_event("File Created", "File 'data.txt' has been created.");
    log_event("Error Occurred", "An error occurred while processing data.");

    // Print the last 10 events
    printf("\nLast 10 Events:\n");
    for (int i = num_events - 10; i < num_events; i++) {
        printf("%s [%s] %s: %s\n", asctime(localtime(&events[i].timestamp)), events[i].event_type, events[i].event_description, events[i].event_description + strlen(events[i].event_description) - strlen(strchr(events[i].event_description, '\n')));
    }

    // System shutdown
    log_event("System Shutdown", "The system is being shut down.");

    return 0;
}