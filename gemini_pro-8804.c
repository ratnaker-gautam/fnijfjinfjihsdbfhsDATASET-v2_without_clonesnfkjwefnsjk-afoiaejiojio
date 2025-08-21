//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100

typedef struct log_entry {
    char *message;
    time_t timestamp;
} log_entry;

log_entry log[MAX_LOG_ENTRIES];
int log_size = 0;

void log_event(const char *format, ...) {
    va_list args;
    va_start(args, format);

    char *message = NULL;
    vasprintf(&message, format, args);

    if (message != NULL) {
        if (log_size < MAX_LOG_ENTRIES) {
            log[log_size].message = message;
            log[log_size].timestamp = time(NULL);
            log_size++;
        } else {
            printf("Error: Log is full\n");
            free(message);
        }
    } else {
        printf("Error: Could not allocate memory for log message\n");
    }

    va_end(args);
}

void print_log() {
    for (int i = 0; i < log_size; i++) {
        printf("%s: %s\n", ctime(&log[i].timestamp), log[i].message);
    }
}

int main() {
    log_event("Started program");
    log_event("Opened file %s", "test.txt");
    log_event("Wrote data to file");
    log_event("Closed file");

    print_log();

    return 0;
}