//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_SIZE 1024

typedef struct {
    char ip[16];
    char method[10];
    char path[256];
    int status;
    int bytes_sent;
    char user_agent[256];
    char timestamp[32];
} LogEntry;

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    LogEntry entries[MAX_LOG_ENTRIES];
    int num_entries = 0;

    char line[MAX_LOG_ENTRY_SIZE];
    while (fgets(line, MAX_LOG_ENTRY_SIZE, log_file)!= NULL) {
        if (num_entries >= MAX_LOG_ENTRIES) {
            printf("Log file is too large.\n");
            fclose(log_file);
            return 1;
        }

        LogEntry *entry = &entries[num_entries];
        memset(entry, 0, sizeof(LogEntry));

        char *token = strtok(line, " ");
        strncpy(entry->ip, token, sizeof(entry->ip));

        token = strtok(NULL, " ");
        strncpy(entry->method, token, sizeof(entry->method));

        token = strtok(NULL, " ");
        strncpy(entry->path, token, sizeof(entry->path));

        token = strtok(NULL, " ");
        entry->status = atoi(token);

        token = strtok(NULL, " ");
        entry->bytes_sent = atoi(token);

        token = strtok(NULL, " ");
        strncpy(entry->user_agent, token, sizeof(entry->user_agent));

        strncpy(entry->timestamp, line, sizeof(entry->timestamp));

        num_entries++;
    }

    fclose(log_file);

    printf("Number of entries: %d\n", num_entries);

    printf("IP Address\tMethod\tPath\tStatus\tBytes Sent\tUser Agent\tTimestamp\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\t%s\t%d\t%d\t%s\t%s\n",
            entries[i].ip,
            entries[i].method,
            entries[i].path,
            entries[i].status,
            entries[i].bytes_sent,
            entries[i].user_agent,
            entries[i].timestamp);
    }

    return 0;
}