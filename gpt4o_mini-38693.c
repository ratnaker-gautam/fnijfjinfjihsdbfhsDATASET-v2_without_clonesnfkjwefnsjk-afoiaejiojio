//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <errno.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_SIZE 256
#define TIMESTAMP_SIZE 20

// Function Prototypes
void log_event(const char *event);
void get_timestamp(char *buffer, size_t size);
void initialize_log_file();

// Main Function
int main() {
    initialize_log_file();

    char event[MAX_EVENT_SIZE];

    printf("Event Logger - Type your event (type 'exit' to quit):\n");
    
    while (1) {
        printf("Event: ");
        if (fgets(event, sizeof(event), stdin) == NULL) {
            perror("Failed to read event");
            continue;
        }

        // Remove newline character
        event[strcspn(event, "\n")] = 0;

        if (strcmp(event, "exit") == 0) {
            break;
        }

        log_event(event);
    }

    printf("Exiting Event Logger.\n");
    return 0;
}

// Function to initialize the log file
void initialize_log_file() {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }
    fclose(file);
}

// Function to log an event
void log_event(const char *event) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Failed to open log file");
        return;
    }

    char timestamp[TIMESTAMP_SIZE];
    get_timestamp(timestamp, sizeof(timestamp));

    fprintf(file, "[%s] %s\n", timestamp, event);
    fclose(file);
}

// Function to get the current timestamp
void get_timestamp(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    
    if (tm_info == NULL) {
        perror("Failed to get local time");
        snprintf(buffer, size, "unknown");
        return;
    }

    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}