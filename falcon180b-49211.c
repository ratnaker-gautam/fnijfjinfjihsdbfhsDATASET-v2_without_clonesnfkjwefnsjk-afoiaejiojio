//Falcon-180B DATASET v1.0 Category: System event logger ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_LENGTH 1000

// Struct to hold log entries
typedef struct {
    char message[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

// Function to add a log entry
void add_log_entry(LogEntry *log, const char *message) {
    strncpy(log->message, message, MAX_LOG_ENTRY_LENGTH - 1);
    log->message[MAX_LOG_ENTRY_LENGTH - 1] = '\0';
    log->timestamp = time(NULL);
}

// Function to print the log
void print_log(LogEntry *log, int num_entries) {
    printf("Log:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", ctime(&log[i].timestamp), log[i].message);
    }
}

// Main function
int main() {
    // Initialize log
    LogEntry log[MAX_LOG_ENTRIES];
    int num_entries = 0;

    // Example usage
    add_log_entry(&log[num_entries], "Program started");
    num_entries++;

    int x = 5;
    char *message = malloc(20);
    sprintf(message, "x is %d", x);
    add_log_entry(&log[num_entries], message);
    num_entries++;

    free(message);

    print_log(log, num_entries);

    return 0;
}