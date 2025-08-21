//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_LINES 100000
#define MAX_WORD_LENGTH 100
#define MAX_IP_LENGTH 20
#define MAX_USER_AGENTS_LENGTH 200

typedef struct {
    char ip[MAX_IP_LENGTH];
    char user_agent[MAX_USER_AGENTS_LENGTH];
    int status_code;
} LogEntry;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    LogEntry log_entries[MAX_LOG_LINES];
    int num_entries = 0;

    char line[1024];
    while (fgets(line, sizeof(line), log_file)!= NULL) {
        if (num_entries >= MAX_LOG_LINES) {
            printf("Log file is too large.\n");
            fclose(log_file);
            return 1;
        }

        LogEntry *entry = &log_entries[num_entries++];
        char *token = strtok(line, " ");
        if (token == NULL || strcmp(token, "GET")!= 0) {
            continue;
        }

        token = strtok(NULL, " ");
        strncpy(entry->ip, token, MAX_IP_LENGTH);

        token = strtok(NULL, " ");
        strncpy(entry->user_agent, token, MAX_USER_AGENTS_LENGTH);

        entry->status_code = atoi(strtok(NULL, " "));
    }

    fclose(log_file);

    printf("Number of entries: %d\n", num_entries);

    int total_requests = 0;
    int total_responses_200 = 0;
    int total_responses_404 = 0;

    for (int i = 0; i < num_entries; i++) {
        total_requests++;

        if (log_entries[i].status_code == 200) {
            total_responses_200++;
        } else if (log_entries[i].status_code == 404) {
            total_responses_404++;
        }
    }

    printf("Total requests: %d\n", total_requests);
    printf("Total responses 200: %d\n", total_responses_200);
    printf("Total responses 404: %d\n", total_responses_404);

    return 0;
}