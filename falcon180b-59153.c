//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 1000000

typedef struct {
    char ip[16];
    char timestamp[32];
    char method[10];
    char url[1024];
    int status_code;
} LogEntry;

int compare_entries(const void *a, const void *b) {
    const LogEntry *entry_a = (const LogEntry *)a;
    const LogEntry *entry_b = (const LogEntry *)b;

    if (strcmp(entry_a->ip, entry_b->ip)!= 0) {
        return strcmp(entry_a->ip, entry_b->ip);
    } else if (strcmp(entry_a->timestamp, entry_b->timestamp)!= 0) {
        return strcmp(entry_a->timestamp, entry_b->timestamp);
    } else if (strcmp(entry_a->method, entry_b->method)!= 0) {
        return strcmp(entry_a->method, entry_b->method);
    } else if (strcmp(entry_a->url, entry_b->url)!= 0) {
        return strcmp(entry_a->url, entry_b->url);
    } else {
        return 0;
    }
}

int main(int argc, char *argv[]) {
    FILE *log_file = fopen("logfile.txt", "r");

    if (log_file == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    LogEntry *entries = malloc(MAX_LOG_ENTRIES * sizeof(LogEntry));
    int entry_count = 0;

    while (fscanf(log_file, "%15s %30s %9s %1023s %d\n", entries[entry_count].ip, entries[entry_count].timestamp, entries[entry_count].method, entries[entry_count].url, &entries[entry_count].status_code)!= EOF) {
        entry_count++;
    }

    fclose(log_file);

    qsort(entries, entry_count, sizeof(LogEntry), compare_entries);

    for (int i = 0; i < entry_count; i++) {
        printf("%15s %30s %9s %1023s %d\n", entries[i].ip, entries[i].timestamp, entries[i].method, entries[i].url, entries[i].status_code);
    }

    free(entries);

    return 0;
}