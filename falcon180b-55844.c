//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LEN 1024

typedef struct {
    time_t timestamp;
    char ip[16];
    char method[8];
    char url[256];
    char user_agent[512];
} log_entry_t;

int compare_log_entries(const void *a, const void *b) {
    const log_entry_t *entry_a = (const log_entry_t *)a;
    const log_entry_t *entry_b = (const log_entry_t *)b;

    if (entry_a->timestamp > entry_b->timestamp) {
        return -1;
    } else if (entry_a->timestamp < entry_b->timestamp) {
        return 1;
    } else {
        return 0;
    }
}

void print_log_entry(const log_entry_t *entry) {
    printf("%ld - %s - \"%s %s HTTP/%s\"\n",
           entry->timestamp,
           entry->ip,
           entry->method,
           entry->url,
           entry->user_agent);
}

int main() {
    // Initialize log
    log_entry_t log[MAX_LOG_ENTRIES];
    int num_entries = 0;

    // Read log file
    FILE *fp = fopen("access.log", "r");
    if (fp == NULL) {
        printf("Error: could not open log file.\n");
        return 1;
    }

    char line[MAX_LOG_ENTRY_LEN];
    while (fgets(line, MAX_LOG_ENTRY_LEN, fp)!= NULL) {
        log_entry_t entry;
        if (sscanf(line, "%*s %*s %*s [%*[^]] %*s] \"%*s %*s HTTP/%*s\" %ld %*d \"%[^\"]\" \"%[^\"]\"",
                   &entry.timestamp, entry.ip, entry.method, entry.url, entry.user_agent)!= 5) {
            printf("Error: invalid log entry.\n");
            continue;
        }

        if (num_entries >= MAX_LOG_ENTRIES) {
            printf("Warning: log is full.\n");
            continue;
        }

        log[num_entries++] = entry;
    }

    fclose(fp);

    // Sort log by timestamp
    qsort(log, num_entries, sizeof(log_entry_t), compare_log_entries);

    // Print log
    printf("Log:\n");
    for (int i = 0; i < num_entries; i++) {
        print_log_entry(&log[i]);
    }

    return 0;
}