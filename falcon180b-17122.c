//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_LINES 1000000
#define MAX_WORD_LEN 100
#define MAX_IP_LEN 16

typedef struct {
    char ip[MAX_IP_LEN];
    char method[MAX_WORD_LEN];
    char url[MAX_WORD_LEN];
    char user_agent[MAX_WORD_LEN];
    time_t timestamp;
} LogEntry;

void add_log_entry(LogEntry* entry) {
    FILE* log_file = fopen("log.txt", "a");
    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    fprintf(log_file, "%s - - [%s] \"%s %s %s\"\n", entry->ip, ctime(&entry->timestamp), entry->method, entry->url, entry->user_agent);

    fclose(log_file);
}

int main() {
    FILE* log_file = fopen("log.txt", "r");
    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    LogEntry entries[MAX_LOG_LINES];
    int num_entries = 0;

    char line[4096];
    while (fgets(line, sizeof(line), log_file)!= NULL) {
        if (num_entries >= MAX_LOG_LINES) {
            printf("Error: too many log entries.\n");
            exit(1);
        }

        LogEntry* entry = &entries[num_entries];
        memset(entry, 0, sizeof(LogEntry));

        char* token = strtok(line, " ");
        strncpy(entry->ip, token, MAX_IP_LEN);

        token = strtok(NULL, " ");
        strncpy(entry->method, token, MAX_WORD_LEN);

        token = strtok(NULL, " ");
        strncpy(entry->url, token, MAX_WORD_LEN);

        token = strtok(NULL, " ");
        strncpy(entry->user_agent, token, MAX_WORD_LEN);

        entry->timestamp = strtol(line, NULL, 10);

        ++num_entries;
    }

    fclose(log_file);

    printf("Number of log entries: %d\n", num_entries);

    for (int i = 0; i < num_entries; ++i) {
        add_log_entry(&entries[i]);
    }

    return 0;
}