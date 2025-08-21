//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_SIZE 1024

typedef struct {
    char ip_address[16];
    char request_method[10];
    char request_url[2048];
    char response_code[10];
    char user_agent[256];
    time_t timestamp;
} log_entry;

void parse_log_entry(char* raw_log_entry, log_entry* entry) {
    char* token = strtok(raw_log_entry, " ");
    strcpy(entry->ip_address, token);

    token = strtok(NULL, " ");
    strcpy(entry->request_method, token);

    token = strtok(NULL, " ");
    strncpy(entry->request_url, token, sizeof(entry->request_url) - 1);

    token = strtok(NULL, " ");
    strcpy(entry->response_code, token);

    token = strtok(NULL, " ");
    strncpy(entry->user_agent, token, sizeof(entry->user_agent) - 1);

    entry->timestamp = time(NULL);
}

int compare_log_entries(const void* a, const void* b) {
    const log_entry* entry_a = (const log_entry*)a;
    const log_entry* entry_b = (const log_entry*)b;

    if (entry_a->timestamp > entry_b->timestamp) {
        return -1;
    } else if (entry_a->timestamp < entry_b->timestamp) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE* log_file = fopen("access.log", "r");
    if (log_file == NULL) {
        fprintf(stderr, "Error: Could not open log file.\n");
        return 1;
    }

    log_entry log_entries[MAX_LOG_ENTRIES];
    int num_log_entries = 0;

    char raw_log_entry[MAX_LOG_ENTRY_SIZE];
    while (fgets(raw_log_entry, sizeof(raw_log_entry), log_file)!= NULL) {
        parse_log_entry(raw_log_entry, &log_entries[num_log_entries]);
        num_log_entries++;
    }

    qsort(log_entries, num_log_entries, sizeof(log_entry), compare_log_entries);

    for (int i = 0; i < num_log_entries; i++) {
        printf("%s - %s %s %s\n", log_entries[i].ip_address, log_entries[i].request_method, log_entries[i].request_url, log_entries[i].response_code);
    }

    fclose(log_file);

    return 0;
}