//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the log file name
#define LOG_FILE "my_log.txt"

// Define the maximum size of a log message
#define MAX_LOG_MESSAGE_SIZE 1024

// Define the different log levels
#define LOG_LEVEL_DEBUG 0
#define LOG_LEVEL_INFO 1
#define LOG_LEVEL_WARN 2
#define LOG_LEVEL_ERROR 3

// Define the log level names
const char *log_level_names[] = {
    "DEBUG",
    "INFO",
    "WARN",
    "ERROR"
};

// Write a log message to the log file
void write_log_message(int log_level, const char *message) {
    // Get the current time
    time_t current_time = time(NULL);

    // Open the log file
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Error opening log file");
        return;
    }

    // Write the log message to the file
    fprintf(log_file, "%s %s %s\n", ctime(&current_time), log_level_names[log_level], message);

    // Close the log file
    fclose(log_file);
}

// Main function
int main() {
    // Write some log messages to the file
    write_log_message(LOG_LEVEL_DEBUG, "This is a debug message");
    write_log_message(LOG_LEVEL_INFO, "This is an info message");
    write_log_message(LOG_LEVEL_WARN, "This is a warning message");
    write_log_message(LOG_LEVEL_ERROR, "This is an error message");

    return 0;
}