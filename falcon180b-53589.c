//Falcon-180B DATASET v1.0 Category: System event logger ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define MAX_LOG_ENTRIES 100

typedef struct {
    time_t timestamp;
    char message[MAX_LOG_SIZE];
} LogEntry;

LogEntry log[MAX_LOG_ENTRIES];
int log_index = 0;

void log_event(const char* message) {
    if (log_index >= MAX_LOG_ENTRIES) {
        log_index = 0;
    }

    LogEntry* entry = &log[log_index];
    entry->timestamp = time(NULL);
    strncpy(entry->message, message, MAX_LOG_SIZE);
    log_index++;
}

void print_log() {
    if (log_index == 0) {
        printf("Log is empty\n");
        return;
    }

    printf("Log:\n");
    for (int i = 0; i < log_index; i++) {
        LogEntry* entry = &log[i % MAX_LOG_ENTRIES];
        printf("%s - %s\n", ctime(&entry->timestamp), entry->message);
    }
}

int main() {
    log_event("Program started");
    printf("Log event: Program started\n");

    log_event("First log message");
    printf("Log event: First log message\n");

    log_event("Second log message");
    printf("Log event: Second log message\n");

    sleep(1);

    print_log();

    return 0;
}