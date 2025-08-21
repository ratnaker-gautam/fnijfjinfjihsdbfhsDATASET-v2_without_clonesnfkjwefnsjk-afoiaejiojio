//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 10000
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    char ip[16];
    char date[20];
    char time[8];
    char request[MAX_LOG_ENTRY_LENGTH];
    int status_code;
} LogEntry;

int compare_entries(const void *a, const void *b) {
    const LogEntry *entry_a = (const LogEntry *) a;
    const LogEntry *entry_b = (const LogEntry *) b;

    if (entry_a->status_code > entry_b->status_code) {
        return -1;
    } else if (entry_a->status_code < entry_b->status_code) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *log_file;
    char log_entry[MAX_LOG_ENTRY_LENGTH];
    LogEntry log_entries[MAX_LOG_ENTRIES];
    int num_entries = 0;

    log_file = fopen("access.log", "r");

    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    while (fgets(log_entry, MAX_LOG_ENTRY_LENGTH, log_file)!= NULL) {
        if (num_entries >= MAX_LOG_ENTRIES) {
            printf("Error: too many log entries.\n");
            exit(1);
        }

        LogEntry *entry = &log_entries[num_entries];
        memset(entry, 0, sizeof(LogEntry));

        char *ip_start = strstr(log_entry, " ");
        strncpy(entry->ip, ip_start + 1, 15);

        char *date_time_start = strstr(log_entry, " ");
        strncpy(entry->date, date_time_start + 1, 19);

        char *request_start = strstr(log_entry, " ");
        strncpy(entry->request, request_start + 1, MAX_LOG_ENTRY_LENGTH - 1);

        char *status_code_start = strstr(log_entry, " ");
        entry->status_code = atoi(status_code_start + 1);

        num_entries++;
    }

    fclose(log_file);

    qsort(log_entries, num_entries, sizeof(LogEntry), compare_entries);

    for (int i = 0; i < num_entries; i++) {
        printf("%-15s %-19s %-8s %s\n", log_entries[i].ip, log_entries[i].date, log_entries[i].time, log_entries[i].request);
    }

    return 0;
}