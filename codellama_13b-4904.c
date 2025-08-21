//Code Llama-13B DATASET v1.0 Category: System event logger ; Style: safe
/*
 * C System Event Logger Example Program
 *
 * This program logs system events to a file in a safe way.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 1024

typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} event_t;

void log_event(const char *message) {
    // Get current timestamp
    time_t timestamp = time(NULL);

    // Allocate memory for the event
    event_t *event = malloc(sizeof(event_t));
    if (event == NULL) {
        fprintf(stderr, "Error: Unable to allocate memory for event.\n");
        return;
    }

    // Set the event message and timestamp
    strncpy(event->message, message, MAX_EVENT_SIZE);
    event->timestamp = timestamp;

    // Open the log file in append mode
    FILE *log_file = fopen("log.txt", "a");
    if (log_file == NULL) {
        fprintf(stderr, "Error: Unable to open log file.\n");
        free(event);
        return;
    }

    // Write the event to the log file
    fprintf(log_file, "%s\n", event->message);
    fprintf(log_file, "%s\n", ctime(&event->timestamp));

    // Close the log file
    fclose(log_file);

    // Free the event memory
    free(event);
}

int main(void) {
    // Log a few events
    log_event("System started.");
    log_event("User logged in.");
    log_event("User logged out.");
    log_event("System shut down.");

    return 0;
}