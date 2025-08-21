//Falcon-180B DATASET v1.0 Category: System event logger ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define LOG_ENTRY_SIZE 256

// Log entry structure
typedef struct {
    char message[LOG_ENTRY_SIZE];
    time_t timestamp;
} LogEntry;

// Function prototypes
void log_event(const char* message);
void print_log(FILE* logfile);

int main() {
    FILE* logfile = fopen("event_log.txt", "a");
    if (logfile == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    // Example log entries
    log_event("Program started.");
    log_event("Initialized database connection.");
    log_event("Received user input.");

    fclose(logfile);
    return 0;
}

// Log an event to the log file
void log_event(const char* message) {
    time_t current_time = time(NULL);
    struct tm* time_info = localtime(&current_time);
    char timestamp_string[32];
    strftime(timestamp_string, sizeof(timestamp_string), "%Y-%m-%d %H:%M:%S", time_info);

    LogEntry entry = {
       .message = message,
       .timestamp = current_time
    };

    FILE* logfile = fopen("event_log.txt", "a");
    if (logfile == NULL) {
        printf("Error: Could not open log file.\n");
        return;
    }

    fprintf(logfile, "%s - %s\n", timestamp_string, entry.message);
    fclose(logfile);
}

// Print the contents of the log file
void print_log(FILE* logfile) {
    rewind(logfile);

    LogEntry entry;
    while (fscanf(logfile, "%s - %[^\n]", entry.message, entry.message + LOG_ENTRY_SIZE - 1) == 2) {
        printf("%s - %s\n", ctime(&entry.timestamp), entry.message);
    }

    fclose(logfile);
}