//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the log level and the log file name
#define MAX_LOG_LEVEL 4
#define MAX_LOG_FILE_SIZE 100000
#define LOG_FILE_NAME "log.txt"

// Define the log format string
#define LOG_FORMAT "%d %p:%c %m\n"

// Structure to hold the log data
typedef struct {
    int level;
    char date[20];
    char time[20];
    char source[50];
    char message[100];
} log_data_t;

// Function to parse the log file and extract the log data
void parse_log(const char *log_file_name, log_data_t *log_data) {
    FILE *log_file = fopen(log_file_name, "r");
    if (log_file == NULL) {
        perror("Error opening log file");
        return;
    }

    char buffer[1024];
    while (fgets(buffer, 1024, log_file) != NULL) {
        // Check if the line is a log message
        if (sscanf(buffer, LOG_FORMAT, &log_data->level, &log_data->date, &log_data->time, &log_data->source, &log_data->message) == 5) {
            // Extract the log data and update the structure
            log_data->level = log_data->level > MAX_LOG_LEVEL ? MAX_LOG_LEVEL : log_data->level;
            strcpy(log_data->date, buffer + 0);
            strcpy(log_data->time, buffer + 11);
            strcpy(log_data->source, buffer + 19);
            strcpy(log_data->message, buffer + 21);
        }
    }

    fclose(log_file);
}

// Function to write the log data to a file
void write_log(log_data_t *log_data, const char *file_name) {
    FILE *file = fopen(file_name, "a");
    if (file == NULL) {
        perror("Error opening log file");
        return;
    }

    char buffer[1024];
    snprintf(buffer, 1024, LOG_FORMAT, log_data->level, log_data->date, log_data->time, log_data->source, log_data->message);
    fputs(buffer, file);

    fclose(file);
}

int main(int argc, char **argv) {
    // Check if the user specified the log file name
    if (argc < 2) {
        printf("Usage: %s <log_file_name>\n", argv[0]);
        return 1;
    }

    // Open the log file and extract the log data
    log_data_t log_data;
    parse_log(argv[1], &log_data);

    // Write the log data to a file
    write_log(&log_data, LOG_FILE_NAME);

    return 0;
}