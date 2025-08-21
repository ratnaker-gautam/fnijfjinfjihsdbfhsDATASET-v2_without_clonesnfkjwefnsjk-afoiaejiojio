//Falcon-180B DATASET v1.0 Category: System event logger ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000 // Maximum number of log entries
#define LOG_ENTRY_SIZE 256 // Maximum size of a log entry

// Struct to hold log entries
typedef struct {
    char message[LOG_ENTRY_SIZE]; // Log message
    time_t timestamp; // Timestamp of the log entry
} log_entry_t;

static log_entry_t log_entries[MAX_LOG_ENTRIES]; // Array to hold log entries
static int num_entries = 0; // Number of log entries

// Function to add a log entry
void add_log_entry(const char* message) {
    if (num_entries >= MAX_LOG_ENTRIES) {
        printf("Error: Log is full\n");
        return;
    }

    strncpy(log_entries[num_entries].message, message, LOG_ENTRY_SIZE - 1);
    log_entries[num_entries].message[LOG_ENTRY_SIZE - 1] = '\0'; // Null terminate the string
    log_entries[num_entries].timestamp = time(NULL);
    num_entries++;
}

// Function to print the log
void print_log() {
    if (num_entries == 0) {
        printf("Log is empty\n");
        return;
    }

    printf("Log:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", ctime(&log_entries[i].timestamp), log_entries[i].message);
    }
}

// Main function
int main() {
    add_log_entry("Program started");

    // Example log entries
    add_log_entry("Variable x initialized to 5");
    add_log_entry("Function foo called");

    print_log();

    return 0;
}