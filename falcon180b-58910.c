//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 200

typedef struct {
    char *ip_address;
    char *request_method;
    char *request_uri;
    int response_code;
} log_entry_t;

int main() {
    log_entry_t log_entries[MAX_LOG_ENTRIES];
    int num_entries = 0;
    FILE *log_file;
    char line[MAX_LOG_ENTRY_LENGTH];
    char *token;
    int i;

    // Open the log file
    log_file = fopen("access.log", "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    // Read the log entries
    while (fgets(line, MAX_LOG_ENTRY_LENGTH, log_file)!= NULL) {
        if (num_entries >= MAX_LOG_ENTRIES) {
            printf("Warning: Maximum number of log entries reached.\n");
            break;
        }

        // Parse the log entry
        token = strtok(line, " ");
        if (token == NULL) {
            printf("Warning: Invalid log entry.\n");
            continue;
        }
        log_entries[num_entries].ip_address = strdup(token);

        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Warning: Invalid log entry.\n");
            continue;
        }
        log_entries[num_entries].request_method = strdup(token);

        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Warning: Invalid log entry.\n");
            continue;
        }
        log_entries[num_entries].request_uri = strdup(token);

        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Warning: Invalid log entry.\n");
            continue;
        }
        log_entries[num_entries].response_code = atoi(token);

        // Increment the number of entries
        num_entries++;
    }

    // Close the log file
    fclose(log_file);

    // Print the log entries
    printf("Log Entries:\n");
    printf("---------------------\n");
    for (i = 0; i < num_entries; i++) {
        printf("IP Address: %s\n", log_entries[i].ip_address);
        printf("Request Method: %s\n", log_entries[i].request_method);
        printf("Request URI: %s\n", log_entries[i].request_uri);
        printf("Response Code: %d\n", log_entries[i].response_code);
        printf("\n");
    }

    return 0;
}