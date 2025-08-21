//Falcon-180B DATASET v1.0 Category: System event logger ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    char message[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

static LogEntry log[MAX_LOG_ENTRIES];
static int log_count = 0;

void add_log_entry(const char* msg) {
    if (log_count >= MAX_LOG_ENTRIES) {
        fprintf(stderr, "Error: Log is full.\n");
        return;
    }

    LogEntry entry;
    strncpy(entry.message, msg, MAX_LOG_ENTRY_LENGTH - 1);
    entry.message[MAX_LOG_ENTRY_LENGTH - 1] = '\0';

    time_t now = time(NULL);
    entry.timestamp = now;

    log[log_count++] = entry;
}

void print_log() {
    if (log_count == 0) {
        printf("Log is empty.\n");
        return;
    }

    for (int i = 0; i < log_count; i++) {
        LogEntry entry = log[i];
        printf("%s (%ld)\n", entry.message, entry.timestamp);
    }
}

int main() {
    add_log_entry("Program started.");

    // Your program code goes here

    add_log_entry("Program finished.");

    print_log();

    return 0;
}