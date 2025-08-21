//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1024
#define MAX_TIMESTAMP_LENGTH 64

typedef struct {
    char entry[MAX_ENTRY_LENGTH];
    time_t timestamp;
} entry_t;

typedef struct {
    entry_t entries[MAX_ENTRIES];
    int num_entries;
} log_t;

log_t *create_log() {
    log_t *log = (log_t *)malloc(sizeof(log_t));
    if (log == NULL) {
        fprintf(stderr, "Error: failed to allocate memory for log.\n");
        exit(EXIT_FAILURE);
    }
    log->num_entries = 0;
    return log;
}

void add_entry(log_t *log, const char *entry) {
    if (log->num_entries >= MAX_ENTRIES) {
        fprintf(stderr, "Error: log is full.\n");
        exit(EXIT_FAILURE);
    }
    strncpy(log->entries[log->num_entries].entry, entry, MAX_ENTRY_LENGTH);
    log->entries[log->num_entries].timestamp = time(NULL);
    log->num_entries++;
}

void print_log(const log_t *log) {
    printf("Log:\n");
    for (int i = 0; i < log->num_entries; i++) {
        printf("%s (%ld)\n", log->entries[i].entry, log->entries[i].timestamp);
    }
}

void free_log(log_t *log) {
    free(log);
}

int main() {
    log_t *log = create_log();
    add_entry(log, "Program started");

    while (true) {
        char input[MAX_ENTRY_LENGTH];
        printf("Enter a string to add to the log: ");
        fgets(input, MAX_ENTRY_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';
        add_entry(log, input);
    }

    free_log(log);
    return 0;
}