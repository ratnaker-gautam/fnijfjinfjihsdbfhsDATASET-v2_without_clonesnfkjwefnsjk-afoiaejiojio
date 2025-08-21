//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 100000
#define MAX_LOG_ENTRY_LENGTH 512

struct log_entry {
    char ip[16];
    char method[8];
    char url[256];
    char user_agent[512];
    int status_code;
    int bytes_sent;
    time_t timestamp;
};

int compare_log_entries(const void *a, const void *b) {
    const struct log_entry *entry1 = a;
    const struct log_entry *entry2 = b;

    if (entry1->timestamp > entry2->timestamp) {
        return -1;
    } else if (entry1->timestamp < entry2->timestamp) {
        return 1;
    } else {
        return 0;
    }
}

void print_log_entry(const struct log_entry *entry) {
    printf("IP: %s\n", entry->ip);
    printf("Method: %s\n", entry->method);
    printf("URL: %s\n", entry->url);
    printf("User Agent: %s\n", entry->user_agent);
    printf("Status Code: %d\n", entry->status_code);
    printf("Bytes Sent: %d\n", entry->bytes_sent);
    printf("Timestamp: %s\n", ctime(&entry->timestamp));
}

int main() {
    FILE *log_file;
    struct log_entry log_entries[MAX_LOG_ENTRIES];
    int num_entries = 0;

    log_file = fopen("access.log", "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    while (fscanf(log_file, "%15s %7s %255s %511s %d %d [%s]\n",
                  &log_entries[num_entries].ip,
                  &log_entries[num_entries].method,
                  &log_entries[num_entries].url,
                  &log_entries[num_entries].user_agent,
                  &log_entries[num_entries].status_code,
                  &log_entries[num_entries].bytes_sent,
                  &log_entries[num_entries].timestamp) == 7) {
        num_entries++;
        if (num_entries >= MAX_LOG_ENTRIES) {
            printf("Error: Log file is too large.\n");
            fclose(log_file);
            return 1;
        }
    }

    qsort(log_entries, num_entries, sizeof(struct log_entry), compare_log_entries);

    printf("Log Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        print_log_entry(&log_entries[i]);
    }

    fclose(log_file);
    return 0;
}