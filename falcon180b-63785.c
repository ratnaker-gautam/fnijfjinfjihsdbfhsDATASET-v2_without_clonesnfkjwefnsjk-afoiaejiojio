//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 10000
#define MAX_LOG_ENTRY_LENGTH 256
#define MAX_IP_LENGTH 16

typedef struct {
    char ip[MAX_IP_LENGTH];
    char method[MAX_LOG_ENTRY_LENGTH];
    char url[MAX_LOG_ENTRY_LENGTH];
    char user_agent[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

int main() {
    FILE *log_file = fopen("access.log", "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    LogEntry log_entries[MAX_LOG_ENTRIES];
    int num_entries = 0;

    while (fscanf(log_file, "%15s %15s %15s %*s %*s %*s %ld", log_entries[num_entries].ip, log_entries[num_entries].method, log_entries[num_entries].url, &log_entries[num_entries].timestamp) == 4) {
        if (num_entries == MAX_LOG_ENTRIES) {
            printf("Error: Maximum number of log entries reached.\n");
            fclose(log_file);
            return 1;
        }
        num_entries++;
    }

    fclose(log_file);

    printf("Number of log entries: %d\n", num_entries);

    printf("\n");
    printf("IP Address\tMethod\tURL\tUser Agent\tTimestamp\n");
    printf("-----------------------------------------------------------\n");

    for (int i = 0; i < num_entries; i++) {
        char timestamp_str[64];
        strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", localtime(&log_entries[i].timestamp));
        printf("%-15s %-15s %-15s %-15s %s\n", log_entries[i].ip, log_entries[i].method, log_entries[i].url, log_entries[i].user_agent, timestamp_str);
    }

    return 0;
}