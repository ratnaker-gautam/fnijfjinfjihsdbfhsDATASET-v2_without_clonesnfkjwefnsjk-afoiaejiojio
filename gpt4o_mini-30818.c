//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_LENGTH 256

// Enum to represent the severity of events
typedef enum {
    INFO,
    WARNING,
    ERROR
} EventSeverity;

// Function to get the current timestamp
const char* get_current_timestamp() {
    static char buffer[20];
    time_t rawtime;
    struct tm * timeinfo;

    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);

    return buffer;
}

// Function to log an event to the log file
void log_event(EventSeverity severity, const char* message) {
    FILE *log_file = fopen(LOG_FILE, "a");
    
    if (log_file == NULL) {
        perror("Unable to open log file");
        exit(EXIT_FAILURE);
    }

    const char* severity_str;
    switch (severity) {
        case INFO:
            severity_str = "INFO";
            break;
        case WARNING:
            severity_str = "WARNING";
            break;
        case ERROR:
            severity_str = "ERROR";
            break;
        default:
            severity_str = "UNKNOWN";
    }

    fprintf(log_file, "[%s] [%s] %s\n", get_current_timestamp(), severity_str, message);
    fclose(log_file);
}

// Main function
int main() {
    printf("Welcome to the Event Logger!\n");

    // Log some events
    log_event(INFO, "Application started.");
    log_event(WARNING, "Memory usage is high.");
    log_event(ERROR, "Failed to open the configuration file.");
    log_event(INFO, "Application is shutting down.");

    printf("Events have been logged to %s.\n", LOG_FILE);
    
    return 0;
}