//Code Llama-13B DATASET v1.0 Category: Log analysis ; Style: shocked
// Shocked Log Analysis Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1000

// Function to parse a log line and extract the timestamp and message
void parse_log_line(char *log_line, char *timestamp, char *message) {
    // Find the first occurrence of a colon in the log line
    char *colon_index = strchr(log_line, ':');
    // If there is no colon, return
    if (colon_index == NULL) {
        return;
    }
    // Copy the timestamp from the log line to the timestamp buffer
    strncpy(timestamp, log_line, colon_index - log_line);
    // Copy the message from the log line to the message buffer
    strcpy(message, colon_index + 1);
}

// Function to check if a log line is a crash log
int is_crash_log(char *log_line) {
    // Check if the log line contains the string "Crash"
    if (strstr(log_line, "Crash") != NULL) {
        return 1;
    }
    return 0;
}

// Function to check if a log line is a warning log
int is_warning_log(char *log_line) {
    // Check if the log line contains the string "Warning"
    if (strstr(log_line, "Warning") != NULL) {
        return 1;
    }
    return 0;
}

// Function to print the summary of the log analysis
void print_summary(int num_crashes, int num_warnings) {
    printf("Number of crashes: %d\n", num_crashes);
    printf("Number of warnings: %d\n", num_warnings);
}

int main(int argc, char *argv[]) {
    // Check if the user provided a log file as a command-line argument
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }
    // Open the log file and check if it was successful
    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error: Unable to open log file %s\n", argv[1]);
        return 1;
    }
    // Initialize the timestamp and message buffers
    char timestamp[32];
    char message[1024];
    // Initialize the number of crashes and warnings
    int num_crashes = 0;
    int num_warnings = 0;
    // Read each line of the log file
    while (fgets(timestamp, sizeof(timestamp), log_file) != NULL) {
        // Parse the log line and extract the timestamp and message
        parse_log_line(timestamp, timestamp, message);
        // Check if the log line is a crash log
        if (is_crash_log(message)) {
            num_crashes++;
        }
        // Check if the log line is a warning log
        if (is_warning_log(message)) {
            num_warnings++;
        }
    }
    // Print the summary of the log analysis
    print_summary(num_crashes, num_warnings);
    // Close the log file
    fclose(log_file);
    return 0;
}