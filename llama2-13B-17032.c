//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <syslog.h>

#define MAX_EVENT_LENGTH 1024
#define MAX_LOG_FILES 10

// Structure to hold event data
typedef struct {
    char *message;
    int severity;
    struct tm timestamp;
} event_t;

// Function to format event data for logging
void format_event(event_t *event, char *message, int severity) {
    char timestamp_str[20];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", &event->timestamp);
    fprintf(stderr, "%s [%d] %s\n", timestamp_str, severity, message);
}

int main() {
    // Initialize log file names
    char log_file_names[MAX_LOG_FILES][20];
    for (int i = 0; i < MAX_LOG_FILES; i++) {
        sprintf(log_file_names[i], "log_%d.txt", i);
    }

    // Open log files
    FILE *log_files[MAX_LOG_FILES];
    for (int i = 0; i < MAX_LOG_FILES; i++) {
        log_files[i] = fopen(log_file_names[i], "a");
        if (log_files[i] == NULL) {
            perror("Error opening log file");
            exit(EXIT_FAILURE);
        }
    }

    // Read events from standard input
    char event_buffer[MAX_EVENT_LENGTH];
    while (fgets(event_buffer, MAX_EVENT_LENGTH, stdin) != NULL) {
        // Parse event data
        event_t event;
        char *message = event_buffer;
        int severity = atoi(message);
        message = strtok(message, " ");

        // Format event data for logging
        format_event(&event, message, severity);

        // Log event to appropriate log file
        for (int i = 0; i < MAX_LOG_FILES; i++) {
            if (severity > i) {
                break;
            }
            fprintf(log_files[i], "%s", event.message);
        }
    }

    // Close log files
    for (int i = 0; i < MAX_LOG_FILES; i++) {
        fclose(log_files[i]);
    }

    return 0;
}