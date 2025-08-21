//Falcon-180B DATASET v1.0 Category: System event logger ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Event types
#define EVENT_TYPE_ERROR 0
#define EVENT_TYPE_WARNING 1
#define EVENT_TYPE_INFO 2

// Event structure
typedef struct {
    int type;
    char *message;
    time_t timestamp;
} Event;

// Log file path
#define LOG_FILE_PATH "event_log.txt"

// Function prototypes
void log_event(Event *event);
void print_events(FILE *file);

// Main function
int main() {
    FILE *log_file = fopen(LOG_FILE_PATH, "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    // Example events
    Event error_event = {
       .type = EVENT_TYPE_ERROR,
       .message = "An error occurred",
       .timestamp = time(NULL)
    };

    Event warning_event = {
       .type = EVENT_TYPE_WARNING,
       .message = "A warning was triggered",
       .timestamp = time(NULL)
    };

    Event info_event = {
       .type = EVENT_TYPE_INFO,
       .message = "Some info was logged",
       .timestamp = time(NULL)
    };

    // Log events
    log_event(&error_event);
    log_event(&warning_event);
    log_event(&info_event);

    // Print events
    print_events(log_file);

    // Close log file
    fclose(log_file);

    return 0;
}

// Log event function
void log_event(Event *event) {
    FILE *log_file = fopen(LOG_FILE_PATH, "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return;
    }

    fprintf(log_file, "Type: %d\nMessage: %s\nTimestamp: %ld\n\n", event->type, event->message, event->timestamp);

    fclose(log_file);
}

// Print events function
void print_events(FILE *file) {
    fprintf(file, "Event log:\n");

    FILE *log_file = fopen(LOG_FILE_PATH, "r");
    if (log_file == NULL) {
        fprintf(file, "No events found.\n");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), log_file)!= NULL) {
        fprintf(file, "%s", line);
    }

    fclose(log_file);
}