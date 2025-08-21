//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_LOG_SIZE (1024 * 1024) // 1 MB
#define LOG_FILE "/var/log/syslog"

typedef struct {
    time_t timestamp;
    char message[MAX_LOG_SIZE];
} LogEntry;

void log_event(const char* message) {
    LogEntry entry;
    time(&entry.timestamp);
    strncpy(entry.message, message, MAX_LOG_SIZE - 1);
    entry.message[MAX_LOG_SIZE - 1] = '\0';

    int log_fd = open(LOG_FILE, O_RDWR | O_APPEND | O_CREAT, 0644);
    if (log_fd == -1) {
        fprintf(stderr, "Failed to open log file: %s\n", LOG_FILE);
        exit(1);
    }

    if (ftruncate(log_fd, 0) == -1) {
        fprintf(stderr, "Failed to truncate log file: %s\n", LOG_FILE);
        close(log_fd);
        exit(1);
    }

    if (write(log_fd, &entry, sizeof(LogEntry))!= sizeof(LogEntry)) {
        fprintf(stderr, "Failed to write to log file: %s\n", LOG_FILE);
        close(log_fd);
        exit(1);
    }

    close(log_fd);
}

int main() {
    log_event("System started");

    // Simulate some events
    for (int i = 0; i < 10; ++i) {
        log_event(printf("Event %d", i + 1));
    }

    return 0;
}