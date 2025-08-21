//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 10
#define MAX_ENTRY_LENGTH 100
#define MAX_LOG_SIZE 1000

typedef struct {
    char entry[MAX_ENTRY_LENGTH];
    int count;
} entry_t;

typedef struct {
    int count;
    entry_t entries[MAX_ENTRIES];
} log_t;

void init_log(log_t *log) {
    memset(log, 0, sizeof(log_t));
}

int add_entry(log_t *log, char *entry) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (log->entries[i].count == 0) {
            strncpy(log->entries[i].entry, entry, MAX_ENTRY_LENGTH);
            log->entries[i].count = 1;
            return i;
        }
    }
    return -1;
}

int check_log(log_t *log, char *entry) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (log->entries[i].count > 0 && strcmp(log->entries[i].entry, entry) == 0) {
            log->entries[i].count++;
            return i;
        }
    }
    return -1;
}

void print_log(log_t *log) {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (log->entries[i].count > 0) {
            printf("%d: %s\n", log->entries[i].count, log->entries[i].entry);
        }
    }
}

int main() {
    log_t log;
    init_log(&log);

    char input[MAX_ENTRY_LENGTH];
    while (1) {
        printf("Enter a line of text: ");
        fgets(input, MAX_ENTRY_LENGTH, stdin);

        int entry_index = add_entry(&log, input);
        if (entry_index == -1) {
            printf("Log is full.\n");
        } else {
            printf("Entry added: %s\n", input);
        }

        int check_index = check_log(&log, input);
        if (check_index!= -1) {
            printf("Duplicate entry found: %s\n", input);
        }

        if (log.entries[0].count == 0) {
            printf("No entries in log.\n");
        } else {
            print_log(&log);
        }
    }

    return 0;
}