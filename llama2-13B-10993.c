//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LOG_SIZE 100000

// Structure to hold log line information
typedef struct {
    char date[20];  // Date and time of log entry
    char username[50];  // Username of the user who made the log entry
    char message[255];  // Message of the log entry
    int priority;  // Priority of the log entry (e.g. error, warning, info)
} log_entry_t;

// Function to parse log line and fill in struct
void parse_log_line(log_entry_t *entry, char *line) {
    // Extract date and time
    strcpy(entry->date, line);
    // Extract username
    strtok(line, " ");
    strcpy(entry->username, line);
    // Extract message
    strtok(line, " ");
    strcpy(entry->message, line);
    // Extract priority
    strtok(line, " ");
    entry->priority = atoi(line);
}

// Function to print out statistics
void print_stats(log_entry_t *log, int num_entries) {
    int i;
    int num_errors = 0;
    int num_warnings = 0;
    int num_infos = 0;

    for (i = 0; i < num_entries; i++) {
        if (log[i].priority == 1) {  // Error
            num_errors++;
        } else if (log[i].priority == 2) {  // Warning
            num_warnings++;
        } else {  // Info
            num_infos++;
        }
    }

    printf("Log Analysis Report\n");
    printf("----------------------\n");
    printf("Total Log Entries: %d\n", num_entries);
    printf("Error Count: %d (%.2f%% of total)\n", num_errors,
           (double)num_errors / num_entries * 100);
    printf("Warning Count: %d (%.2f%% of total)\n", num_warnings,
           (double)num_warnings / num_entries * 100);
    printf("Info Count: %d (%.2f%% of total)\n", num_infos,
           (double)num_infos / num_entries * 100);
}

int main(int argc, char *argv[]) {
    // Open log file
    FILE *log_file = fopen("log.txt", "r");

    // Check if file open succeeded
    if (log_file == NULL) {
        printf("Error opening log file\n");
        return 1;
    }

    // Read log file line by line
    char line[MAX_LINE_LENGTH];
    log_entry_t log[MAX_LOG_SIZE];
    int num_entries = 0;

    while (fgets(line, MAX_LINE_LENGTH, log_file) != NULL) {
        // Parse log line and fill in struct
        parse_log_line(&log[num_entries], line);
        num_entries++;

        // Check if we've reached max number of entries
        if (num_entries >= MAX_LOG_SIZE) {
            break;
        }
    }

    // Close log file
    fclose(log_file);

    // Print out statistics
    print_stats(log, num_entries);

    return 0;
}