//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_LENGTH 1024
#define MAX_LOG_FILES 10

// Structure to hold log data
typedef struct {
    char timestamp[20];
    char log_level[10];
    char message[MAX_LOG_LENGTH];
} log_data_t;

// Function to generate a timestamp in the format "YYYY-MM-DD HH:MM:SS"
void generate_timestamp(char *timestamp) {
    time_t now;
    struct tm *time_info;

    time(&now);
    time_info = localtime(&now);

    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", time_info);
}

// Function to write log data to a file
void write_log(log_data_t *log_data, const char *filename) {
    FILE *file = fopen(filename, "a");

    fprintf(file, "%s %s %s\n", log_data->timestamp, log_data->log_level, log_data->message);

    fclose(file);
}

// Function to handle log messages
void handle_log(log_data_t *log_data, const char *log_level) {
    char *filename;

    // Check if the log level is set to "ERROR" or higher
    if (strcmp(log_level, "ERROR") >= 0) {
        filename = "error.log";
    } else if (strcmp(log_level, "WARNING") >= 0) {
        filename = "warning.log";
    } else {
        filename = "info.log";
    }

    // Write the log data to the corresponding file
    write_log(log_data, filename);
}

int main() {
    // Initialize log data
    log_data_t log_data;
    generate_timestamp(log_data.timestamp);
    log_data.log_level[0] = 'I'; // Initialize log level to "INFO"
    log_data.message[0] = '\0';

    // Handle log messages
    handle_log(&log_data, "ERROR");
    handle_log(&log_data, "WARNING");
    handle_log(&log_data, "INFO");

    // Clean up
    system("rm -f error*.log warning*.log info*.log");

    return 0;
}