//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_EVENT_LENGTH 256
#define LOG_FILE "system_events.log"

// Enumeration for log levels
typedef enum {
    INFO,
    WARNING,
    ERROR
} LogLevel;

// Function to get the current timestamp as a string
const char* current_timestamp() {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    static char timestamp[20];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", t);
    return timestamp;
}

// Function to get string representation of the log level
const char* log_level_to_string(LogLevel level) {
    switch (level) {
        case INFO: return "INFO";
        case WARNING: return "WARNING";
        case ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

// Function to log an event to the log file
void log_event(const char* event_description, LogLevel level) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (!log_file) {
        fprintf(stderr, "Could not open log file for writing.\n");
        return;
    }

    fprintf(log_file, "[%s] [%s] %s\n", current_timestamp(), log_level_to_string(level), event_description);
    fclose(log_file);
}

// Function to simulate system events
void simulate_events() {
    log_event("System initialized.", INFO);
    sleep(1);
    
    log_event("Checking disk space.", INFO);
    sleep(1);
    
    log_event("Disk space is low.", WARNING);
    sleep(1);
    
    log_event("Disk space recovery process started.", INFO);
    sleep(2);
    
    log_event("Disk space recovery failed.", ERROR);
    sleep(1);
    
    log_event("System shutdown initiated.", INFO);
    sleep(1);
    
    log_event("System shutdown completed.", INFO);
}

int main() {
    // Initiate event simulation
    printf("Starting system event logger...\n");
    simulate_events();
    
    // Display the contents of the log file
    printf("Log file contents:\n");
    char buffer[MAX_EVENT_LENGTH];
    FILE *log_file = fopen(LOG_FILE, "r");
    if (log_file) {
        while (fgets(buffer, sizeof(buffer), log_file)) {
            printf("%s", buffer);
        }
        fclose(log_file);
    } else {
        fprintf(stderr, "Could not open log file for reading.\n");
    }

    return 0;
}