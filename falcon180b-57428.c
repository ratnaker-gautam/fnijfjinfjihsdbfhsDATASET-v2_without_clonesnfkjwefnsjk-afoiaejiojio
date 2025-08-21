//Falcon-180B DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000 // Maximum number of log entries
#define MAX_LOG_ENTRY_SIZE 100 // Maximum size of a single log entry

// Struct to represent a log entry
typedef struct {
    char message[MAX_LOG_ENTRY_SIZE];
    time_t timestamp;
} LogEntry;

// Global variables to store the log
LogEntry log[MAX_LOG_SIZE];
int log_size = 0;

// Function to add a new log entry
void add_log_entry(const char* message) {
    if (log_size >= MAX_LOG_SIZE) {
        printf("Log is full, cannot add more entries.\n");
        return;
    }

    strncpy(log[log_size].message, message, MAX_LOG_ENTRY_SIZE);
    log[log_size].timestamp = time(NULL);
    log_size++;
}

// Function to print the entire log
void print_log() {
    printf("Log:\n");
    for (int i = 0; i < log_size; i++) {
        printf("%s - %ld\n", log[i].message, log[i].timestamp);
    }
}

// Function to save the log to a file
void save_log_to_file(const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Could not open file '%s' for writing.\n", filename);
        return;
    }

    for (int i = 0; i < log_size; i++) {
        fprintf(file, "%s - %ld\n", log[i].message, log[i].timestamp);
    }

    fclose(file);
    printf("Log saved to file '%s'.\n", filename);
}

int main() {
    // Add some initial log entries
    add_log_entry("Program started.");
    add_log_entry("Initializing system...");

    // Do some work here...

    // Add more log entries
    add_log_entry("Work completed successfully.");
    add_log_entry("Shutting down system...");

    // Print and save the log
    print_log();
    save_log_to_file("log.txt");

    return 0;
}