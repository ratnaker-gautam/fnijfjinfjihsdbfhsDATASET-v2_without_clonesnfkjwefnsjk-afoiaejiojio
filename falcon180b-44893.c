//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_LENGTH 1024

// Struct to hold log entries
typedef struct {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_LENGTH];
} LogEntry;

// Function to log a message
void log_message(const char* message) {
    static LogEntry log[MAX_LOG_ENTRIES];
    static int next_index = 0;

    // Get current timestamp
    time_t now = time(NULL);

    // Add message to log
    strncpy(log[next_index].message, message, MAX_LOG_ENTRY_LENGTH - 1);
    log[next_index].timestamp = now;

    // Increment index and wrap around if necessary
    next_index = (next_index + 1) % MAX_LOG_ENTRIES;
}

// Function to print the log
void print_log() {
    static LogEntry log[MAX_LOG_ENTRIES];
    static int next_index = 0;
    int count = 0;

    // Print log entries in reverse order
    for (int i = next_index - 1; i >= 0 && count < MAX_LOG_ENTRIES; i = (i - 1 + MAX_LOG_ENTRIES) % MAX_LOG_ENTRIES) {
        if (log[i].timestamp!= 0) {
            printf("[%s] %s\n", ctime(&log[i].timestamp), log[i].message);
            count++;
        }
    }
}

// Function to check for intrusion attempts
void check_for_intrusions() {
    // TODO: Implement intrusion detection logic here
}

int main() {
    // Initialize logging
    log_message("Intrusion detection system started");

    // Check for intrusions every 5 seconds
    while (1) {
        check_for_intrusions();
        sleep(5);
    }

    return 0;
}