//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define LOGFILE "event_log.txt"
#define MAX_EVENT_LENGTH 256

// Enumeration for event types
typedef enum {
    INFO,
    WARNING,
    ERROR
} EventType;

// Function to get the current timestamp
const char* get_timestamp() {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    static char buff[20];
    strftime(buff, sizeof(buff), "%Y-%m-%d %H:%M:%S", t);
    return buff;
}

// Function to format event type to a string
const char* event_type_to_string(EventType type) {
    switch (type) {
        case INFO: return "INFO";
        case WARNING: return "WARNING";
        case ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

// Function to log an event
void log_event(EventType type, const char* message) {
    FILE *file = fopen(LOGFILE, "a");
    if (!file) {
        perror("Could not open log file");
        return;
    }

    fprintf(file, "[%s] [%s]: %s\n", get_timestamp(), event_type_to_string(type), message);
    fclose(file);
}

// Function to simulate some system activity
void simulate_system_activity() {
    char events[5][MAX_EVENT_LENGTH] = {
        "System booted successfully.",
        "User logged in.",
        "Disk usage exceeded 85%.",
        "Unauthorized access attempt detected!",
        "System shutting down..."
    };

    for (int i = 0; i < 5; i++) {
        int event_type = rand() % 3; // Randomly select event type
        log_event(event_type, events[i]);

        // Simulate delay between events
        sleep(1);
    }
}

// Function to read the log file and display contents
void read_log_file() {
    char ch;
    FILE *file = fopen(LOGFILE, "r");
    if (!file) {
        perror("Could not open log file");
        return;
    }

    printf("---- Event Log ----\n");
    while ((ch = fgetc(file)) != EOF) {
        putchar(ch);
    }
    fclose(file);
    printf("-------------------\n");
}

// Main function to execute the event logger
int main() {
    printf("Surprisingly Amazing Event Logger\n");
    printf("Initializing...\n");
    
    // Clearing the log file before starting
    FILE *file = fopen(LOGFILE, "w");
    if (file) fclose(file);

    // Simulate system activity
    simulate_system_activity();

    // Read and display the log file
    read_log_file();

    printf("Process Completed!\n");
    return 0;
}