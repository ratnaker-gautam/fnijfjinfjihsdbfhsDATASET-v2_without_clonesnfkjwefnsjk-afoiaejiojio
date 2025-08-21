//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000

typedef struct {
    char ip_address[16];
    char method[8];
    char url[256];
    char user_agent[256];
    int status_code;
    int bytes_sent;
    int bytes_received;
    time_t timestamp;
} log_entry;

int compare_log_entries(const void* a, const void* b) {
    const log_entry* entry_a = (const log_entry*)a;
    const log_entry* entry_b = (const log_entry*)b;

    if(entry_a->timestamp > entry_b->timestamp) {
        return -1;
    } else if(entry_a->timestamp < entry_b->timestamp) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE* log_file = fopen("log.txt", "r");
    if(log_file == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    log_entry* log_entries = (log_entry*)malloc(MAX_LOG_ENTRIES * sizeof(log_entry));
    int num_entries = 0;

    while(fscanf(log_file, "%s %s %s %s %d %d %d %ld\n", log_entries[num_entries].ip_address, log_entries[num_entries].method, log_entries[num_entries].url, log_entries[num_entries].user_agent, &log_entries[num_entries].status_code, &log_entries[num_entries].bytes_sent, &log_entries[num_entries].bytes_received, &log_entries[num_entries].timestamp) == 8) {
        num_entries++;
        if(num_entries == MAX_LOG_ENTRIES) {
            break;
        }
    }

    fclose(log_file);

    qsort(log_entries, num_entries, sizeof(log_entry), compare_log_entries);

    for(int i = 0; i < num_entries; i++) {
        printf("%s %s %s %s %d %d %d %ld\n", log_entries[i].ip_address, log_entries[i].method, log_entries[i].url, log_entries[i].user_agent, log_entries[i].status_code, log_entries[i].bytes_sent, log_entries[i].bytes_received, log_entries[i].timestamp);
    }

    free(log_entries);
    return 0;
}