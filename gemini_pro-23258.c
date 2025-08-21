//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum size of a log line
#define MAX_LOG_LINE_SIZE 1024

// Define the maximum number of log lines to store in memory
#define MAX_LOG_LINES 1000

// Define the structure of a log line
typedef struct {
    time_t timestamp;
    char *message;
} log_line;

// Create an array of log lines
log_line log_lines[MAX_LOG_LINES];

// The current number of log lines in the array
int num_log_lines = 0;

// Add a log line to the array
void add_log_line(time_t timestamp, char *message) {
    // Check if the array is full
    if (num_log_lines == MAX_LOG_LINES) {
        // If the array is full, remove the oldest log line
        memmove(log_lines, log_lines + 1, (num_log_lines - 1) * sizeof(log_line));
        num_log_lines--;
    }

    // Add the new log line to the array
    log_lines[num_log_lines].timestamp = timestamp;
    log_lines[num_log_lines].message = strdup(message);
    num_log_lines++;
}

// Print the log lines to the console
void print_log_lines() {
    for (int i = 0; i < num_log_lines; i++) {
        printf("%s: %s\n", ctime(&log_lines[i].timestamp), log_lines[i].message);
    }
}

// Free the memory allocated for the log lines
void free_log_lines() {
    for (int i = 0; i < num_log_lines; i++) {
        free(log_lines[i].message);
    }
}

// Main function
int main() {
    // Add some log lines to the array
    add_log_line(time(NULL), "Log line 1");
    add_log_line(time(NULL), "Log line 2");
    add_log_line(time(NULL), "Log line 3");

    // Print the log lines to the console
    print_log_lines();

    // Free the memory allocated for the log lines
    free_log_lines();

    return 0;
}