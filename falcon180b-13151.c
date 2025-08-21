//Falcon-180B DATASET v1.0 Category: System event logger ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/stat.h>

#define MAX_LOG_SIZE 10000 // Maximum size of the log file in bytes
#define LOG_FILE_NAME "event_log.txt" // Name of the log file

typedef struct {
    time_t timestamp; // Timestamp of the event
    char event[100]; // Event description
} Event;

void log_event(char* event_description) {
    Event new_event;
    strcpy(new_event.event, event_description);
    time(&new_event.timestamp); // Get the current timestamp

    FILE* log_file = fopen(LOG_FILE_NAME, "a"); // Open the log file in append mode
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    if (ftell(log_file) >= MAX_LOG_SIZE) { // Check if the log file has reached its maximum size
        printf("Warning: Log file has reached its maximum size. Deleting old events...\n");
        fclose(log_file);
        remove(LOG_FILE_NAME); // Delete the old log file
        log_file = fopen(LOG_FILE_NAME, "a"); // Create a new log file
        if (log_file == NULL) {
            printf("Error: Could not create new log file.\n");
            exit(1);
        }
    }

    fprintf(log_file, "%s - %s\n", ctime(&new_event.timestamp), new_event.event); // Write the event to the log file
    fclose(log_file);
}

int main() {
    srand(time(NULL)); // Initialize the random number generator with the current time

    int num_events = rand() % 10 + 1; // Generate a random number of events between 1 and 10

    for (int i = 0; i < num_events; i++) {
        char event_description[100];
        sprintf(event_description, "Event %d", i + 1); // Create a description of the event
        log_event(event_description); // Log the event
        printf("Event %d logged.\n", i + 1);
    }

    return 0;
}