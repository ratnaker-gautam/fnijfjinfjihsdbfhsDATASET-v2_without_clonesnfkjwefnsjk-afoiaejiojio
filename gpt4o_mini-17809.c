//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_EVENTS 100
#define LOG_FILE "event_log.txt"

// Structure to hold event details
typedef struct {
    char event_description[256];
    time_t event_time;
} Event;

// Function to get current time as a string
const char* get_current_time() {
    time_t now = time(NULL);
    return ctime(&now);
}

// Function to log an event to a file
void log_event(const char *description) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }
    
    fprintf(file, "[%s] %s\n", get_current_time(), description);
    fclose(file);
}

// Main function to drive the event logger
int main() {
    Event events[MAX_EVENTS];
    int event_count = 0;

    printf("Welcome to the System Event Logger!\n");
    printf("Type 'exit' to close the program.\n");

    while (1) {
        char user_input[256];
        
        printf("Enter event description: ");
        fgets(user_input, sizeof(user_input), stdin);
        
        // Remove newline character from input
        user_input[strcspn(user_input, "\n")] = 0;
        
        // Check for exit condition
        if (strcmp(user_input, "exit") == 0) {
            break;
        }
        
        // Log the event
        if (event_count < MAX_EVENTS) {
            strcpy(events[event_count].event_description, user_input);
            events[event_count].event_time = time(NULL);
            log_event(user_input);
            event_count++;
            printf("Event logged successfully!\n");
        } else {
            printf("Log limit reached! Can't log any more events.\n");
        }
    }

    // Summary of logged events
    printf("\nSummary of logged events:\n");
    for (int i = 0; i < event_count; i++) {
        printf("Event %d: %s at %s", i + 1, events[i].event_description, ctime(&events[i].event_time));
    }

    printf("Exiting the System Event Logger...\n");
    return EXIT_SUCCESS;
}