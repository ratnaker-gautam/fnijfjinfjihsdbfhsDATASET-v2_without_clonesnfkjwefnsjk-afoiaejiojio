//Falcon-180B DATASET v1.0 Category: System event logger ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define MAX_LOG_ENTRY_SIZE 256

// Struct to hold log entries
typedef struct {
    char message[MAX_LOG_ENTRY_SIZE];
    time_t timestamp;
} log_entry_t;

// Global log
log_entry_t log[MAX_LOG_SIZE];
int log_size = 0;

// Function to log a message
void log_message(const char* message) {
    // Check if log is full
    if (log_size >= MAX_LOG_SIZE) {
        printf("ERROR: Log is full!\n");
        return;
    }

    // Add entry to log
    strncpy(log[log_size].message, message, MAX_LOG_ENTRY_SIZE);
    log[log_size].timestamp = time(NULL);
    log_size++;
}

// Function to print log
void print_log() {
    if (log_size == 0) {
        printf("Log is empty.\n");
        return;
    }

    for (int i = 0; i < log_size; i++) {
        printf("%s - %s\n", ctime(&log[i].timestamp), log[i].message);
    }
}

int main() {
    log_message("Program started.");

    // Simulate some events
    log_message("Event 1 occurred.");
    log_message("Event 2 occurred.");
    log_message("Event 3 occurred.");

    print_log();

    return 0;
}