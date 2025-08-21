//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define log levels
typedef enum {
    INFO,
    WARNING,
    ERROR,
    DEBUG
} LogLevel;

// Structure for log entries
typedef struct {
    time_t timestamp;
    LogLevel level;
    char message[256];
} LogEntry;

// Function to get the current timestamp as a formatted string
const char* get_timestamp() {
    static char buffer[20];
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);
    return buffer;
}

// Function to log an event to the file
void log_event(const char* filename, LogLevel level, const char* message) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open log file.\n");
        return;
    }

    LogEntry entry;
    entry.timestamp = time(NULL);
    entry.level = level;
    strncpy(entry.message, message, sizeof(entry.message) - 1);
    entry.message[sizeof(entry.message) - 1] = '\0'; // Ensure null termination

    fprintf(file, "[%s] [%s] %s\n", get_timestamp(),
            level == INFO ? "INFO" : level == WARNING ? "WARNING" :
            level == ERROR ? "ERROR" : "DEBUG", entry.message);

    fclose(file);
}

// Function to display the contents of the log file
void display_log(const char* filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open log file.\n");
        return;
    }

    char line[512];
    printf("Log contents:\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }

    fclose(file);
}

// Main function
int main(int argc, char *argv[]) {
    const char *log_file = "event_log.txt";

    // Log some events
    log_event(log_file, INFO, "Application started.");
    log_event(log_file, DEBUG, "Debugging information here.");
    log_event(log_file, WARNING, "This is a warning message.");
    log_event(log_file, ERROR, "An error has occurred.");

    // Display the log contents
    display_log(log_file);

    return 0;
}