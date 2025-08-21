//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1000

typedef struct {
    char ip[16];
    char date[20];
    char time[20];
    char request[MAX_LOG_ENTRY_LENGTH];
    int status_code;
} log_entry_t;

int main() {
    FILE *log_file;
    char log_line[MAX_LOG_ENTRY_LENGTH];
    log_entry_t log_entries[MAX_LOG_ENTRIES];
    int num_entries = 0;

    log_file = fopen("access.log", "r");
    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    while (fgets(log_line, MAX_LOG_ENTRY_LENGTH, log_file)!= NULL) {
        if (num_entries == MAX_LOG_ENTRIES) {
            printf("Warning: maximum number of log entries reached.\n");
            break;
        }

        log_entry_t entry;
        strcpy(entry.ip, log_line);
        strcpy(entry.date, log_line + 10);
        strcpy(entry.time, log_line + 18);
        strcpy(entry.request, log_line + 29);
        entry.status_code = atoi(log_line + 9);

        log_entries[num_entries++] = entry;
    }

    fclose(log_file);

    int total_requests = 0;
    int total_successful_requests = 0;
    int total_failed_requests = 0;

    for (int i = 0; i < num_entries; i++) {
        if (log_entries[i].status_code >= 200 && log_entries[i].status_code <= 299) {
            total_successful_requests++;
        } else {
            total_failed_requests++;
        }

        total_requests++;
    }

    printf("Total requests: %d\n", total_requests);
    printf("Successful requests: %d\n", total_successful_requests);
    printf("Failed requests: %d\n", total_failed_requests);

    return 0;
}