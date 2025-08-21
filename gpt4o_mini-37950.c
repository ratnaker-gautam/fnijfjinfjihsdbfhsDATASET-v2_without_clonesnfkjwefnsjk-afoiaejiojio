//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 2048
#define MAX_LOG_ENTRIES 100

typedef struct {
    char url[MAX_URL_LENGTH];
    int timestamp;
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int count;
} Log;

void log_url(Log *log, const char *url, int timestamp) {
    if (log->count < MAX_LOG_ENTRIES) {
        strncpy(log->entries[log->count].url, url, MAX_URL_LENGTH);
        log->entries[log->count].timestamp = timestamp;
        log->count++;
    } else {
        fprintf(stderr, "Log is full. Cannot log more URLs.\n");
    }
}

void print_log(const Log *log) {
    printf("Logged URLs:\n");
    for (int i = 0; i < log->count; i++) {
        printf("[%d] %s\n", log->entries[i].timestamp, log->entries[i].url);
    }
}

int get_current_timestamp() {
    return (int)time(NULL);
}

void remove_url(Log *log, int index) {
    if (index < 0 || index >= log->count) {
        fprintf(stderr, "Invalid index to remove.\n");
        return;
    }
    for (int i = index; i < log->count - 1; i++) {
        log->entries[i] = log->entries[i + 1];
    }
    log->count--;
}

void handle_url(const char *url, Log *log) {
    int timestamp = get_current_timestamp();
    log_url(log, url, timestamp);
    printf("Handled URL: %s at %d\n", url, timestamp);
}

int main() {
    Log log = { .count = 0 };

    // Example URLs to handle
    const char *urls_to_handle[] = {
        "https://example.com",
        "https://openai.com",
        "https://github.com",
        "https://linux.org"
    };

    for (int i = 0; i < sizeof(urls_to_handle) / sizeof(urls_to_handle[0]); i++) {
        handle_url(urls_to_handle[i], &log);
    }

    print_log(&log);

    // Simulate removal of second URL
    printf("Removing URL at index 1\n");
    remove_url(&log, 1);
    print_log(&log);

    return 0;
}