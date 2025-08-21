//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_SIZE 1024

// Structure to represent a log entry
typedef struct {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_SIZE];
} log_entry_t;

// Array to store the log entries
static log_entry_t log_entries[MAX_LOG_ENTRIES];

// Index of the next log entry to be written
static int next_log_entry_index = 0;

// Function to add a new log entry to the log
void add_log_entry(const char *message) {
    // Get the current time
    time_t timestamp = time(NULL);

    // Copy the message to the log entry
    strncpy(log_entries[next_log_entry_index].message, message, MAX_LOG_ENTRY_SIZE - 1);
    log_entries[next_log_entry_index].timestamp = timestamp;

    // Increment the index of the next log entry to be written
    next_log_entry_index++;

    // If the index has reached the end of the array, wrap it around to the beginning
    if (next_log_entry_index == MAX_LOG_ENTRIES) {
        next_log_entry_index = 0;
    }
}

// Function to print the log entries
void print_log_entries() {
    // Iterate over the log entries
    for (int i = 0; i < next_log_entry_index; i++) {
        // Print the log entry
        printf("%s: %s\n", ctime(&log_entries[i].timestamp), log_entries[i].message);
    }
}

// Main function
int main(int argc, char **argv) {
    // Add some log entries to the log
    add_log_entry("Application started");
    add_log_entry("User logged in");
    add_log_entry("Error occurred");
    add_log_entry("Application stopped");

    // Print the log entries
    print_log_entries();

    return 0;
}