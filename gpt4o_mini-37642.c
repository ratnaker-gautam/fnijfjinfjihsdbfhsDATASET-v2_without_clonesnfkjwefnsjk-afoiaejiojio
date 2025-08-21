//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE_LENGTH 512
#define DATE_FORMAT_LENGTH 11

// Structure to hold log entry information
typedef struct {
    char timestamp[DATE_FORMAT_LENGTH]; 
    char log_level[10];  
    char message[MAX_LINE_LENGTH]; 
} LogEntry;

// Function to parse a log line into a LogEntry structure
int parse_log_line(const char *line, LogEntry *entry) {
    char *token;
    char temp_line[MAX_LINE_LENGTH];

    strncpy(temp_line, line, MAX_LINE_LENGTH); 
    token = strtok(temp_line, " "); // Get timestamp
    if (token == NULL) return 0;
    strncpy(entry->timestamp, token, DATE_FORMAT_LENGTH);

    token = strtok(NULL, " "); // Get log level
    if (token == NULL) return 0;
    strncpy(entry->log_level, token, sizeof(entry->log_level));

    token = strtok(NULL, "\n"); // Get log message
    if (token == NULL) return 0;
    strncpy(entry->message, token, MAX_LINE_LENGTH);
    
    return 1;
}

// Function to analyze log entries based on log level
void analyze_log_line(LogEntry *entry, int *error_count, int *info_count, int *debug_count) {
    if (strcmp(entry->log_level, "ERROR") == 0) {
        (*error_count)++;
    } else if (strcmp(entry->log_level, "INFO") == 0) {
        (*info_count)++;
    } else if (strcmp(entry->log_level, "DEBUG") == 0) {
        (*debug_count)++;
    }
}

// Function to print analysis report
void print_report(int error_count, int info_count, int debug_count) {
    printf("\nLog Analysis Report:\n");
    printf("Total ERROR Logs: %d\n", error_count);
    printf("Total INFO Logs: %d\n", info_count);
    printf("Total DEBUG Logs: %d\n", debug_count);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    LogEntry entry;
    int error_count = 0, info_count = 0, debug_count = 0;

    // Process each line of the log file
    while (fgets(line, sizeof(line), log_file)) {
        if (parse_log_line(line, &entry)) {
            analyze_log_line(&entry, &error_count, &info_count, &debug_count);
        }
    }

    fclose(log_file);
    print_report(error_count, info_count, debug_count);

    return EXIT_SUCCESS;
}