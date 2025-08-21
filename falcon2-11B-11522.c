//Falcon2-11B DATASET v1.0 Category: Log analysis ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <limits.h>

// Function to extract timestamp from log entry
char* extract_timestamp(char* entry) {
    char* timestamp = strtok(entry, " ");
    return timestamp;
}

// Function to extract log level from log entry
char* extract_log_level(char* entry) {
    char* log_level = strtok(NULL, " ");
    return log_level;
}

// Function to extract message from log entry
char* extract_message(char* entry) {
    char* message = strtok(NULL, " ");
    return message;
}

// Function to calculate the total number of log entries
int calculate_total_entries(char* log_file) {
    FILE* log_fp = fopen(log_file, "r");
    if (log_fp == NULL) {
        perror("Error opening log file");
        exit(1);
    }

    int total_entries = 0;
    char line[100];
    while (fgets(line, sizeof(line), log_fp)) {
        total_entries++;
    }

    fclose(log_fp);
    return total_entries;
}

// Function to calculate the number of log entries for each log level
int calculate_log_levels(char* log_file) {
    FILE* log_fp = fopen(log_file, "r");
    if (log_fp == NULL) {
        perror("Error opening log file");
        exit(1);
    }

    int total_entries = 0;
    int log_levels[5] = {0, 0, 0, 0, 0};
    char line[100];
    while (fgets(line, sizeof(line), log_fp)) {
        char* timestamp = extract_timestamp(line);
        char* log_level = extract_log_level(line);
        char* message = extract_message(line);

        // Convert log level to numeric value
        int log_level_value = 0;
        if (strcmp(log_level, "DEBUG") == 0) {
            log_level_value = 1;
        } else if (strcmp(log_level, "INFO") == 0) {
            log_level_value = 2;
        } else if (strcmp(log_level, "WARNING") == 0) {
            log_level_value = 3;
        } else if (strcmp(log_level, "ERROR") == 0) {
            log_level_value = 4;
        } else {
            log_level_value = -1;
        }

        // Update log level count
        if (log_level_value > 0) {
            log_levels[log_level_value - 1]++;
        }

        total_entries++;
    }

    fclose(log_fp);
    return total_entries;
}

// Function to calculate the average log level severity
double calculate_average_severity(int total_entries, int log_levels[5]) {
    int sum = 0;
    for (int i = 1; i < 5; i++) {
        sum += log_levels[i];
    }

    double average_severity = (double)sum / total_entries;
    return average_severity;
}

// Function to display results in a table
void display_results(int total_entries, int log_levels[5]) {
    printf("Total Log Entries: %d\n", total_entries);
    printf("Log Level Counts:\n");
    printf("DEBUG: %d\n", log_levels[0]);
    printf("INFO: %d\n", log_levels[1]);
    printf("WARNING: %d\n", log_levels[2]);
    printf("ERROR: %d\n", log_levels[3]);
    printf("Average Severity: %lf\n", calculate_average_severity(total_entries, log_levels));
}

int main() {
    char* log_file = "log.txt"; // Replace with the name of your log file

    int total_entries = calculate_total_entries(log_file);
    int log_levels[5] = {0, 0, 0, 0, 0};
    int log_entries = calculate_log_levels(log_file);

    display_results(total_entries, log_levels);

    return 0;
}