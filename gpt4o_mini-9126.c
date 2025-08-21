//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define LOG_FILE "holmes_event_log.txt"
#define MAX_EVENT_DESC 256

// Function to get the current timestamp as a string
char* get_current_timestamp() {
    static char timestamp[25];
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(timestamp, sizeof(timestamp) - 1, "%Y-%m-%d %H:%M:%S", t);
    return timestamp;
}

// Function to log an event
void log_event(const char *event_description) {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        perror("Error opening log file");
        return;
    }
    fprintf(file, "[%s] - %s\n", get_current_timestamp(), event_description);
    fclose(file);
}

// Main function to simulate an event logger in a Holmesian analysis setting
int main() {
    char event[MAX_EVENT_DESC];

    // The Deduction Room of 221B Baker Street
    log_event("Sherlock Holmes has commenced his late-night deductions.");

    // Simulating observations and events
    printf("Welcome to the deduction room of Sherlock Holmes. What event would you like to log? (Type 'exit' to stop)\n");

    while (1) {
        printf("Enter event description: ");
        fgets(event, sizeof(event), stdin);
        
        // Remove the newline character from the string
        event[strcspn(event, "\n")] = 0;

        // Check for exit condition
        if (strcmp(event, "exit") == 0) {
            log_event("The deduction session has concluded.");
            break;
        }

        // Log the event with fervor and detail
        char final_event[MAX_EVENT_DESC + 50];
        snprintf(final_event, sizeof(final_event), "Detailed observation logged: %s", event);
        log_event(final_event);
        printf("Event logged: %s\n", event);
    }

    // Displaying the contents of the log file
    printf("Displaying the event log:\n");
    FILE *file = fopen(LOG_FILE, "r");
    if (file) {
        char line[MAX_EVENT_DESC + 30];
        while (fgets(line, sizeof(line), file)) {
            printf("%s", line);
        }
        fclose(file);
    } else {
        printf("Unable to read the log file. It might not exist yet.\n");
    }

    return 0;
}