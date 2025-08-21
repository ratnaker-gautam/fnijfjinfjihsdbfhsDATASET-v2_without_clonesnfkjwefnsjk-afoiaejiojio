//Code Llama-13B DATASET v1.0 Category: Log analysis ; Style: inquisitive
/*
 * C Log Analysis Example Program
 *
 * This program demonstrates how to read and analyze log files in C.
 * It reads log messages from a file and prints the number of errors, warnings, and information messages.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the log levels
#define ERROR 0
#define WARNING 1
#define INFO 2

// Define the log file name
#define LOG_FILE "log.txt"

// Define the log message structure
struct log_message {
    int level;
    char message[1024];
};

// Function to read the log file and print the analysis
void analyze_log() {
    // Open the log file
    FILE *fp = fopen(LOG_FILE, "r");
    if (fp == NULL) {
        printf("Error opening log file\n");
        return;
    }

    // Initialize the log message structure
    struct log_message msg;
    int error_count = 0;
    int warning_count = 0;
    int info_count = 0;

    // Read the log file line by line
    while (fgets(msg.message, sizeof(msg.message), fp) != NULL) {
        // Check the log level
        if (strstr(msg.message, "ERROR") != NULL) {
            error_count++;
        } else if (strstr(msg.message, "WARNING") != NULL) {
            warning_count++;
        } else if (strstr(msg.message, "INFO") != NULL) {
            info_count++;
        }
    }

    // Print the analysis
    printf("Error count: %d\n", error_count);
    printf("Warning count: %d\n", warning_count);
    printf("Info count: %d\n", info_count);

    // Close the log file
    fclose(fp);
}

int main() {
    // Call the analyze_log function
    analyze_log();
    return 0;
}