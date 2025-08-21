//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 10
#define MAX_FIELD_LENGTH 64

// Struct to hold a parsed line of log data
typedef struct {
    char *timestamp;
    char *ip_address;
    char *request_method;
    char *request_url;
    int response_code;
} LogEntry;

// Function to parse a line of log data into a LogEntry struct
LogEntry parse_log_entry(char *line) {
    LogEntry entry = {0};
    char *token;
    int num_fields = 0;

    // Extract fields from line
    token = strtok(line, " ");
    while (token!= NULL && num_fields < MAX_NUM_FIELDS) {
        if (num_fields == 0) {
            entry.timestamp = strdup(token);
        } else if (num_fields == 1) {
            entry.ip_address = strdup(token);
        } else if (num_fields == 2) {
            entry.request_method = strdup(token);
        } else if (num_fields == 3) {
            entry.request_url = strdup(token);
        } else if (num_fields == 4) {
            entry.response_code = atoi(token);
        }
        num_fields++;
        token = strtok(NULL, " ");
    }

    return entry;
}

// Function to print the contents of a LogEntry struct
void print_log_entry(LogEntry entry) {
    printf("Timestamp: %s\n", entry.timestamp);
    printf("IP Address: %s\n", entry.ip_address);
    printf("Request Method: %s\n", entry.request_method);
    printf("Request URL: %s\n", entry.request_url);
    printf("Response Code: %d\n\n", entry.response_code);
}

// Function to read log data from a file and print it in a human-readable format
void analyze_log_file(FILE *file) {
    char line[MAX_LINE_LENGTH];
    LogEntry entry;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        entry = parse_log_entry(line);
        print_log_entry(entry);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    analyze_log_file(file);

    fclose(file);
    return 0;
}