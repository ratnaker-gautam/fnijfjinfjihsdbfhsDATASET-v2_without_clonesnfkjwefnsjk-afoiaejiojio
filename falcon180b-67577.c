//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_ENTRY_LENGTH 500

struct log_entry {
    char ip[16];
    char date[20];
    char request[MAX_ENTRY_LENGTH];
};

int compare_entries(const void *a, const void *b) {
    struct log_entry *entry1 = (struct log_entry *)a;
    struct log_entry *entry2 = (struct log_entry *)b;

    return strcmp(entry1->ip, entry2->ip);
}

void print_entry(struct log_entry *entry) {
    printf("IP: %s\n", entry->ip);
    printf("Date: %s\n", entry->date);
    printf("Request: %s\n\n", entry->request);
}

int main() {
    // Open the log file
    FILE *log_file = fopen("logfile.txt", "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    // Read in the log entries
    struct log_entry log_entries[MAX_LOG_ENTRIES];
    int num_entries = 0;

    char line[MAX_ENTRY_LENGTH];
    while (fgets(line, MAX_ENTRY_LENGTH, log_file)!= NULL) {
        if (num_entries >= MAX_LOG_ENTRIES) {
            printf("Error: Reached maximum number of log entries.\n");
            break;
        }

        struct log_entry *entry = &log_entries[num_entries];
        strcpy(entry->ip, line);

        // Extract the date from the log entry
        char *date_start = strstr(line, "[");
        if (date_start == NULL) {
            printf("Warning: Could not find date in log entry.\n");
            continue;
        }
        date_start += 1;
        char *date_end = strstr(date_start, "]");
        if (date_end == NULL) {
            printf("Warning: Could not find end of date in log entry.\n");
            continue;
        }
        *date_end = '\0';
        strncpy(entry->date, date_start, 20);

        // Extract the request from the log entry
        char *request_start = strstr(line, "GET ");
        if (request_start == NULL) {
            printf("Warning: Could not find request in log entry.\n");
            continue;
        }
        request_start += 4;
        char *request_end = strstr(request_start, " HTTP");
        if (request_end == NULL) {
            printf("Warning: Could not find end of request in log entry.\n");
            continue;
        }
        *request_end = '\0';
        strncpy(entry->request, request_start, MAX_ENTRY_LENGTH - 1);

        num_entries++;
    }

    // Sort the log entries by IP address
    qsort(log_entries, num_entries, sizeof(struct log_entry), compare_entries);

    // Print the sorted log entries
    printf("Sorted log entries:\n");
    for (int i = 0; i < num_entries; i++) {
        print_entry(&log_entries[i]);
    }

    // Close the log file
    fclose(log_file);

    return 0;
}