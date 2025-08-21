//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LINES 100000
#define MAX_LOG_LINE_LENGTH 2048

typedef struct {
    char ip[16];
    char date[32];
    char request[MAX_LOG_LINE_LENGTH];
    int response_code;
    int bytes_sent;
} LogEntry;

int compare_log_entries(const void* a, const void* b) {
    const LogEntry* entry_a = (const LogEntry*)a;
    const LogEntry* entry_b = (const LogEntry*)b;

    if (entry_a->response_code > entry_b->response_code) {
        return -1;
    } else if (entry_a->response_code < entry_b->response_code) {
        return 1;
    } else {
        return 0;
    }
}

void print_log_entry(const LogEntry* entry) {
    printf("%-15s %-30s %-80s %d %d\n", entry->ip, entry->date, entry->request, entry->response_code, entry->bytes_sent);
}

int main() {
    FILE* log_file = fopen("access.log", "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    LogEntry log_entries[MAX_LOG_LINES];
    int num_entries = 0;

    char line[MAX_LOG_LINE_LENGTH];
    while (fgets(line, MAX_LOG_LINE_LENGTH, log_file)!= NULL) {
        if (num_entries >= MAX_LOG_LINES) {
            printf("Error: Reached maximum number of log entries.\n");
            fclose(log_file);
            return 1;
        }

        LogEntry* entry = &log_entries[num_entries];
        strcpy(entry->ip, line);
        strcpy(entry->date, line + 16);
        strcpy(entry->request, line + 32);
        entry->response_code = atoi(line + 10);
        entry->bytes_sent = atoi(line + 14);

        num_entries++;
    }

    fclose(log_file);

    qsort(log_entries, num_entries, sizeof(LogEntry), compare_log_entries);

    for (int i = 0; i < num_entries; i++) {
        print_log_entry(&log_entries[i]);
    }

    return 0;
}