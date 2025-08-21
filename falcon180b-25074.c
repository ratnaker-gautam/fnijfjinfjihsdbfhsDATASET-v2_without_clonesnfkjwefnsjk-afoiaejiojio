//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1024

struct log_entry {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_LENGTH];
};

int log_entries = 0;
struct log_entry log[MAX_LOG_ENTRIES];

void add_log_entry(const char* message) {
    if (log_entries >= MAX_LOG_ENTRIES) {
        return;
    }

    time_t now = time(NULL);
    strncpy(log[log_entries].message, message, MAX_LOG_ENTRY_LENGTH - 1);
    log[log_entries].message[MAX_LOG_ENTRY_LENGTH - 1] = '\0';
    log[log_entries].timestamp = now;

    log_entries++;
}

void print_log() {
    if (log_entries == 0) {
        printf("No log entries found.\n");
        return;
    }

    printf("Log entries:\n");
    for (int i = 0; i < log_entries; i++) {
        printf("[%ld] %s\n", log[i].timestamp, log[i].message);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        char message[MAX_LOG_ENTRY_LENGTH];
        sprintf(message, "Log entry %d", i+1);
        add_log_entry(message);
    }

    print_log();

    return 0;
}