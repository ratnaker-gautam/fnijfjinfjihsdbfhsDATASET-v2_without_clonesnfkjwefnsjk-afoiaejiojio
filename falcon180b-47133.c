//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100

typedef struct {
    time_t timestamp;
    char ip_address[16];
    char request_method[10];
    char request_uri[100];
    char user_agent[100];
} log_entry_t;

void log_entry(log_entry_t* entry) {
    time_t now = time(NULL);
    strftime(entry->timestamp, 20, "%Y-%m-%d %H:%M:%S", localtime(&now));
    printf("%s - %s - %s %s\n", entry->timestamp, entry->ip_address, entry->request_method, entry->request_uri);
}

int main() {
    char buffer[1024];
    char* token;
    log_entry_t log_entries[MAX_LOG_ENTRIES];
    int num_entries = 0;

    while (fgets(buffer, sizeof(buffer), stdin)!= NULL) {
        if (num_entries >= MAX_LOG_ENTRIES) {
            break;
        }

        token = strtok(buffer, " ");
        if (token == NULL) {
            continue;
        }

        strcpy(log_entries[num_entries].ip_address, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }

        strcpy(log_entries[num_entries].request_method, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }

        strcpy(log_entries[num_entries].request_uri, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }

        strcpy(log_entries[num_entries].user_agent, token);
        num_entries++;
    }

    for (int i = 0; i < num_entries; i++) {
        log_entry(&log_entries[i]);
    }

    return 0;
}