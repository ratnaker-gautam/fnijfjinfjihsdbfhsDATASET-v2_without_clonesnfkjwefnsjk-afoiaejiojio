//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1024

struct log_entry {
    char ip[16];
    char date[32];
    char time[32];
    char method[32];
    char url[1024];
    int response_code;
};

int compare_log_entries(const void *a, const void *b) {
    const struct log_entry *entry1 = a;
    const struct log_entry *entry2 = b;

    if (entry1->response_code > entry2->response_code) {
        return -1;
    } else if (entry1->response_code < entry2->response_code) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *log_file;
    char log_entry_buffer[MAX_LOG_ENTRY_LENGTH];
    struct log_entry log_entries[MAX_LOG_ENTRIES];
    int num_log_entries = 0;

    log_file = fopen("access.log", "r");

    if (log_file == NULL) {
        printf("Error: Unable to open log file.\n");
        exit(1);
    }

    while (fgets(log_entry_buffer, MAX_LOG_ENTRY_LENGTH, log_file)!= NULL) {
        if (num_log_entries >= MAX_LOG_ENTRIES) {
            printf("Error: Maximum number of log entries reached.\n");
            exit(1);
        }

        struct log_entry *entry = &log_entries[num_log_entries];
        memset(entry, 0, sizeof(struct log_entry));

        char *token = strtok(log_entry_buffer, " ");
        strncpy(entry->ip, token, 16);

        token = strtok(NULL, " ");
        strncpy(entry->date, token, 32);

        token = strtok(NULL, " ");
        strncpy(entry->time, token, 32);

        token = strtok(NULL, " ");
        strncpy(entry->method, token, 32);

        token = strtok(NULL, " ");
        strncpy(entry->url, token, MAX_LOG_ENTRY_LENGTH - strlen(entry->url));

        entry->response_code = atoi(token);

        num_log_entries++;
    }

    fclose(log_file);

    qsort(log_entries, num_log_entries, sizeof(struct log_entry), compare_log_entries);

    for (int i = 0; i < num_log_entries; i++) {
        printf("%s - %s %s %s %d\n", log_entries[i].ip, log_entries[i].date, log_entries[i].time, log_entries[i].method, log_entries[i].response_code);
    }

    return 0;
}