//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_LEN 1024
#define MAX_LOG_LEN 1024 * 1024

// Structure to hold event data
typedef struct {
    char *message;
    time_t timestamp;
} event_t;

// Function to format event message
void format_event(event_t *event) {
    char buffer[MAX_EVENT_LEN];
    struct tm *time_info;

    // Get current timestamp
    time(NULL);
    time_info = localtime(&event->timestamp);

    // Format message
    strftime(buffer, MAX_EVENT_LEN, "%Y-%m-%d %H:%M:%S", time_info);
    snprintf(buffer, MAX_EVENT_LEN, "Event: %s", event->message);

    // Print formatted message
    printf("%s\n", buffer);
}

// Function to log events
void log_event(char *message) {
    event_t event;

    // Allocate memory for event structure
    event.message = message;
    event.timestamp = time(NULL);

    // Format event message
    format_event(&event);

    // Write event to log file
    FILE *log_file = fopen("log.txt", "a");
    fprintf(log_file, "%s", event.message);
    fclose(log_file);
}

int main() {
    char *message = "Dragon spotted in the kingdom!";
    log_event(message);

    message = "King's knight defeated the dragon!";
    log_event(message);

    message = "Queen's sorceress cast a spell to heal the kingdom!";
    log_event(message);

    return 0;
}