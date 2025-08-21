//Code Llama-13B DATASET v1.0 Category: Log analysis ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <errno.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_LINE_LENGTH 1000

typedef struct {
    char *message;
    int level;
    time_t timestamp;
} LogEntry;

LogEntry log_entries[MAX_LOG_ENTRIES];

int log_index = 0;

void log_message(int level, const char *format, ...) {
    va_list args;
    char message[MAX_LOG_LINE_LENGTH];

    va_start(args, format);
    vsnprintf(message, MAX_LOG_LINE_LENGTH, format, args);
    va_end(args);

    if (log_index >= MAX_LOG_ENTRIES) {
        printf("Log buffer full, dropping oldest entry\n");
        log_index = 0;
    }

    log_entries[log_index].message = strdup(message);
    log_entries[log_index].level = level;
    log_entries[log_index].timestamp = time(NULL);

    log_index++;
}

void print_log() {
    int i;
    for (i = 0; i < log_index; i++) {
        printf("[%s] %s\n", log_entries[i].message, ctime(&log_entries[i].timestamp));
    }
}

int main() {
    log_message(1, "This is a test log message");
    log_message(2, "This is another test log message");
    log_message(3, "This is a third test log message");
    print_log();
    return 0;
}